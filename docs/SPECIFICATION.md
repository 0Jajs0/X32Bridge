# X32 Bridge specification

## Purpose

X32 Bridge is a Windows application that captures the Behringer X32 digital
mixing console's Monitor L/R audio through the X-USB card and streams it over a
local network to one Android tablet. The future Android receiver is a separate
application named **X32 Monitor**. The intended listener uses headphones
connected to the tablet while continuing to control the X32 in Mixing Station.

The console remains responsible for choosing the monitor signal. When the
operator presses SOLO in Mixing Station, the console's existing solo and
monitor configuration changes Monitor L/R; X32 Bridge captures and forwards
that signal. Selecting another channel must make the tablet follow without
interaction with X32 Bridge.

## Confirmed operating setup

- Windows 11 PC, connected to router LAN port 2 over Ethernet.
- Behringer X32 with X-USB expansion card, connected to router LAN port 1.
- One Android tablet connected to the same router over Wi-Fi.
- Mixing Station is used to control the console.
- Headphones are connected to the tablet.
- The network path is local and uses one sender and one receiver in the MVP.

These are the supplied project requirements; no physical equipment has yet
been tested as part of this project.

## Functional requirements

1. Open the Behringer X-USB ASIO device and capture a verified stereo input
   pair carrying the X32 Monitor L/R signal.
2. Send the captured signal over the local network to one configured Android
   receiver.
3. Follow changes to the X32 Monitor L/R signal automatically, including
   channel SOLO changes made using Mixing Station.
4. Provide no channel-selection control. Do not control or reconfigure the
   console and do not interfere with Mixing Station.
5. Keep audio capture and transmission independent of GUI responsiveness.
6. Expose enough operational state to identify device, stream, and failure
   conditions without logging from the real-time callback.
7. Allow the receiver to identify loss, reordering, duplication, interruption,
   and sender restart, and to produce continuous playback using a jitter buffer.
8. Support a single Android receiver in the MVP; the receiver plays stereo
   audio through tablet audio output, including wired or supported wireless
   headphones.

## Non-functional requirements

Priorities, in order:

1. Lowest practical end-to-end latency.
2. High audio quality.
3. Stable transmission without dropouts, crackles, or interruptions.
4. Low CPU and memory overhead.
5. Simple, reliable operation.

No latency, quality, stability, or resource target is considered achieved
until measured on the complete system and documented with test conditions.
Do not trade stability for a theoretical minimum buffer size.

## Initial technical direction

| Area | Initial direction | Status |
| --- | --- | --- |
| Windows language | C++20 | Proposed; not built or verified |
| Build | CMake | Proposed; minimum/tool versions not selected |
| Audio capture | Native ASIO using Behringer X-USB ASIO driver | Required direction; driver/device not yet verified |
| GUI | Qt 6 | Proposed; dependency and version not selected |
| Audio format | 48 kHz, stereo, signed packed 24-bit PCM | Evaluation starting point |
| Transport | Raw PCM over unicast UDP | Evaluation starting point |
| Producer/consumer handoff | Preallocated lock-free SPSC ring buffer | Proposed architecture |
| ASIO buffer | Evaluate 64, 128, and 256 samples where supported | Experimental values |
| Network packet | About 5 ms; protocol proposal uses 233 frames (about 4.85 ms) | Experimental |
| Compression | None initially; evaluate Opus only if tests justify it | Deferred |
| Android background playback | Foreground Service and persistent notification | Requirement for future app |

The uncompressed payload rate at 48 kHz, 2 channels, and 24 bits per sample is
2,304,000 bits/s (2.304 Mbit/s), before packet, UDP/IP, and link-layer overhead.

## MVP scope

### Included

- Windows sender application using X-USB ASIO capture.
- Capture of the verified Monitor L/R card channels.
- One configured Android receiver over local unicast UDP.
- Continuous stream packetization, sequence/timestamp tracking, diagnostics,
  and recovery behavior.
- Separate GUI, capture engine, and network worker.
- A future Android receiver specification sufficient for independent
  implementation.

### Explicitly out of scope

- Android application implementation in this milestone or Windows MVP.
- Multiple tablets, multicast, relay/server infrastructure, or internet
  streaming.
- Channel selection or console control in X32 Bridge.
- Changing console routing automatically.
- Analog input capture as a substitute for X-USB ASIO.
- P16 routing as a substitute for Monitor L/R absent a documented technical
  reason and reviewed change.
- Audio compression in the first prototype.
- Claims of specific latency or stability before hardware testing.

## Assumptions and constraints

- The PC and tablet can reach one another on the router's LAN; Wi-Fi client
  isolation, firewall rules, and router behavior have not been checked.
- The X-USB driver exposes the required inputs through ASIO. This must be
  confirmed on the actual Windows PC.
- Card Out can be assigned to expose Monitor L/R without disturbing existing
  USB users, recordings, or routing. This has not been confirmed.
- The supplied screenshot and user's clarification indicate `Aux out 1-6/Mon`
  is selected for Card Out 1-8. Which card channels in that block carry Monitor
  L/R, and their ASIO input mapping, remain unverified.
- Windows audio device format, ASIO sample-type support, and supported buffer
  sizes depend on installed driver and hardware.
- UDP provides no retransmission or delivery guarantee. The receiver must
  tolerate bounded loss and late packets rather than retransmit time-sensitive
  audio.
- Security/authentication is not defined for an untrusted network. The MVP is
  intended for a trusted private LAN, not direct internet exposure.

## Acceptance evidence

Before calling the MVP functional, verify the source mapping on the physical
console and driver, capture the correct audio pair, confirm automatic following
of SOLO changes, and complete the applicable hardware, network, latency,
stability, resource, and coexistence tests in `TEST_PLAN.md`. Record measured
results and limitations; do not infer success from compilation alone.
