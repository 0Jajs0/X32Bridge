# Windows application architecture

## Design goals

Separate low-latency capture from all potentially blocking work. Keep the audio
engine independent of the proposed Qt 6 GUI. The application captures a
user-selected stereo pair from the ASIO inputs. It does not detect SOLO, choose
X32 channels, or send control messages to the console.

```mermaid
flowchart LR
    X32["X32 signal<br/>selected by console"] --> USB["X-USB card"]
    USB --> ASIO["Behringer ASIO driver"]
    ASIO --> PICK["User-selected ASIO<br/>stereo input pair"]
    PICK --> CB["ASIO callback<br/>copy only; bounded work"]
    CB --> RING["Preallocated lock-free<br/>SPSC audio ring"]
    RING --> NET["Network worker<br/>packetize / counters"]
    NET --> UDP["Unicast UDP over Ethernet"]
    UDP --> WIFI["Router / Wi-Fi"]
    WIFI --> RX["X32 Monitor<br/>jitter buffer / playback"]
    GUI["Qt GUI (proposed)<br/>pair selection / start / stop"] -. "settings / status" .-> CORE["Application core"]
    CORE -. "configure / observe,<br/>never block callback" .-> ASIO
    CORE -.-> NET
```

## Components and planned responsibilities

- `src/audio/`: ASIO device discovery/open/close, reporting available input
  channels and formats, validation of the selected stereo pair, callback
  registration, capture lifecycle, and callback-to-ring transfer.
- `src/network/`: UDP socket setup, destination configuration, protocol
  serialization, sequence and sample counters, packet assembly, send errors,
  and network-thread lifecycle.
- `src/core/`: application lifecycle, configuration validation, coordination
  of audio and network components, and thread-safe status/diagnostics.
- `src/monitoring/`: non-real-time counters, event reporting, and diagnostics
  aggregation; no file logging on the callback.
- `src/app/`: GUI and process entry point. GUI communicates through core
  interfaces or snapshots/signals and never owns real-time callback behavior.
- `include/`: public/internal headers organized to match component boundaries.
- `tests/`: protocol, ring-buffer, conversion, configuration, and other
  non-hardware automated tests. Hardware-dependent tests remain explicitly
  identified.
- `third_party/`: only reviewed dependencies that are not provided by the
  platform or installed driver; avoid vendoring until necessity and licensing
  are established.

These directories describe the component boundaries. Non-empty component
directories contain their initial implementation or public interfaces;
directories that remain reserved may use `.gitkeep` until their first source
is added.

## Threads and ownership

### ASIO callback thread

The ASIO driver invokes the callback with input buffers. Its work must be
strictly bounded: copy the selected input frames into preallocated SPSC storage,
record minimal lock-free counters/overflow state if required, and return.
Callback code must not allocate, log to disk, perform network or GUI work,
wait, acquire a mutex, or call APIs with unpredictable latency. Avoid conversion
or packet construction in the callback; do that on the consumer thread.

Input-pair selection is a setup choice, not a console channel-selection
feature. The user can choose any valid pair exposed by the driver and assign
the two distinct inputs to left and right. If the driver supplies stereo-pair
labels, display them; otherwise identify channels by their driver-reported
names/indices and let the user assign the pair. Do not assume that adjacent
ASIO indices are a stereo pair.

The precise ASIO sample representation and whether an input pair is planar or
interleaved depend on the driver API and must be handled explicitly. The ring
buffer and callback adapter must be designed around the actual ASIO callback
contract without adding blocking work.

### Network worker

A dedicated non-real-time worker consumes captured frames, handles any required
sample conversion to packed signed 24-bit PCM, assembles protocol-sized packets,
and sends UDP datagrams. It owns socket operations and network error handling.
It must not make the ASIO callback wait. If the consumer falls behind, report
the condition and follow a documented bounded-overflow policy.

### GUI and application core

The GUI lets the user select an ASIO device and stereo input pair, configure
the receiver address, start/stop the stream, and view status, levels, and error
counters. The selected pair is immutable while capture is running. Disable the
pair controls during streaming; after stop, a changed selection applies on the
next start. The GUI does not select a console channel, detect SOLO, modify
routing, or perform audio work. Communication with the engine must be
asynchronous or use safe snapshots; GUI stalls must not block the callback.

## Buffering and overflow

Allocate ring storage before starting ASIO and use a lock-free single-producer,
single-consumer design: the ASIO callback is the sole producer; the network
worker is the sole consumer. Specify and test memory ordering, capacity, and
wraparound behavior. Allocate capacity from the selected callback size and a
bounded safety margin; do not grow it on the audio thread.

The callback must never wait for free space. The implementation must define
what happens when a complete callback block cannot be enqueued and make loss
observable. Prefer carrying monotonically increasing capture-frame positions
with queued blocks so the consumer can detect gaps. Any gap policy (such as
emitting silence to preserve the sample timeline versus marking a
discontinuity) must be explicitly implemented and tested; never silently
present stale audio as current.

Packet duration is independent of ASIO callback size. A packet assembler on
the network worker must accumulate/split frames as needed. The initial protocol
proposal uses 233 stereo frames per datagram (about 4.85 ms at 48 kHz) to stay
within a conventional 1500-byte IP MTU, including its 40-byte application
header. This is a starting point, not a measured optimum.

## Scheduling and real-time behavior

Evaluate Windows MMCSS with an appropriate Pro Audio task profile for capture
and, if justified by measurement, the network worker. Verify actual API support
and behavior before relying on it. Do not raise arbitrary thread priorities or
assume scheduling registration succeeds. Handle setup failures visibly while
keeping all non-real-time logging outside the callback.

## Audio conversion and measurements

The initial wire format is 48 kHz stereo packed signed 24-bit PCM. Discover
and validate the ASIO device's supported sample rate, input channel count,
sample type, and buffer sizes. Perform required conversion on the network
worker or another explicitly non-real-time stage. Reject unsupported formats
clearly rather than interpreting samples incorrectly.

Measure callback duration/xruns, ring occupancy/overflow, packet send errors,
receiver loss/reordering, CPU/memory, and complete-system latency. These
measurements and diagnostics must not add blocking work to the callback.

## Lifecycle and failure handling

Startup order should validate configuration, selected input-pair indices, and
destination; open the chosen ASIO device with that pair; allocate buffers;
prepare the UDP worker; then start capture and transmission. Pair changes are
accepted only after stopping the current stream; apply them on a subsequent
ASIO device/capture reconfiguration. Shutdown should stop capture first, drain or
discard bounded queued data by documented policy, stop the worker, close the
socket, and release ASIO resources. Exact ordering must follow the driver API
and be validated under repeated start/stop and failure tests.

Surface missing device, unsupported format, ring overflow, socket error, and
network interruption distinctly. Recovery must not require restarting the
console or disrupting Mixing Station.
