# Development status

## Current milestone

**Project preparation is complete and the first portable core implementation
phase has started.** The ring buffer, protocol codec, UDP sender, network
worker, and unavailable-ASIO abstraction exist and compile locally. No native
Windows ASIO capture, GUI, hardware validation, latency measurement, or Android
source code exists yet.

## Completed

- Documented the objective, hardware/network setup, user workflow, priorities,
  MVP scope, constraints, and proposed technical direction.
- Defined the Windows component boundaries, real-time callback constraints,
  SPSC handoff, and network-worker responsibilities.
- Recorded the X32 Card Out/Monitor L/R and ASIO mappings as unverified and
  provided a safe procedure for confirming them.
- Proposed a version 1 unicast UDP packet format and receiver loss/jitter/
  restart behavior.
- Documented the future Android receiver requirements, Windows build planning,
  hardware test plan, and future-agent instructions.
- Added repository hygiene configuration and the initial CMake project targets.
- Implemented and unit-tested the portable SPSC ring and protocol codec.
- Implemented a separate network worker and cross-platform UDP sender.
- Added a CMake application target and explicit unavailable-ASIO capture state.
- Inspected the supplied Card Outs screenshot and recorded the user's
  clarification that Out 1-8 selects `Aux out 1-6/Mon`; the other visible
  groups select their corresponding Local ranges. The exact card/ASIO channel
  mapping and audio behavior remain unverified.
- Recorded the user-approved interaction: choose a stereo pair from the
  enumerated ASIO inputs, start streaming, and stop before changing the pair.
  X32 Bridge does not detect SOLO or select X32 channels.

## Confirmed versus unverified

### Supplied project facts

- Target PC operating system: Windows 11.
- Console: Behringer X32 with X-USB.
- PC is wired to router LAN port 2; console is wired to LAN port 1; one tablet
  is on Wi-Fi.
- X32 Monitor L/R is the intended source; Mixing Station remains the control
  surface.
- MVP is one receiver, unicast, with no channel selector in X32 Bridge.

These facts describe the requested setup; they have not been independently
tested on physical hardware.

### Unverified

- Which ASIO input pair corresponds to the X32 signal the user wants to hear.
- Whether Monitor L/R is on card channels 7-8.
- Mapping from X-USB card outputs to ASIO input indices.
- Driver channel count, supported formats, sample rate, and buffer sizes.
- Coexistence with existing USB recording/playback/card routing.
- Router Wi-Fi behavior, firewall configuration, and packet-loss conditions.
- End-to-end latency, audio quality, dropout resistance, CPU, and memory use.
- Toolchain, CMake minimum, Qt modules/version, and ASIO integration/licensing.
- Android platform details and tablet audio/lifecycle behavior.

## Technical risks

- An incorrect Card Out mapping could capture the wrong audio or disrupt other
  USB uses; physical verification and a saved routing baseline are mandatory.
- ASIO callback overruns or unsafe code can cause audible dropouts; callback
  work must remain bounded and lock-free, with measurements and stress tests.
- Wi-Fi jitter/loss may require more buffering, increasing latency; tune using
  complete-system measurements rather than assumptions.
- ASIO device formats may not directly match packed 24-bit PCM; conversion and
  supported-device behavior need validation.
- Qt/ASIO SDK choices, distribution, licensing, and versions are not settled.
- Android background playback and device-specific audio policy may affect
  continuity; verify on the intended tablet.

## Decisions and proposals

- Keep X32 Bridge and X32 Monitor separate.
- Use X-USB ASIO capture; let the user choose the stereo pair and stop before
  changing it. The intended console routing remains `Aux out 1-6/Mon`.
- Use a preallocated lock-free SPSC transfer buffer and a separate network
  worker; no network, logging, allocation, or blocking in the ASIO callback.
- Evaluate 48 kHz stereo packed 24-bit PCM over unicast UDP, with protocol
  version 1 proposal in `NETWORK_PROTOCOL.md`.
- Consider MMCSS Pro Audio scheduling, 64/128/256-sample ASIO buffer tests,
  and a configurable jitter buffer; none is yet measured or fixed.
- Defer Opus unless testing demonstrates a need.

## Next steps

1. On the Windows PC, enumerate the X-USB ASIO device and verify which card
   output channels reach which ASIO inputs; do not modify console routing.
2. With a safe test signal, identify the ASIO input pair that carries the
   desired console signal and verify left/right order.
3. Record driver/device capabilities and choose a tested Windows toolchain,
   CMake baseline, GUI/ASIO integration, and dependency/license approach.
4. Review the proposed wire format with the future Android implementer and
   freeze a version 1 test vector before either implementation begins.
5. After the routing and architecture review, add the native Windows ASIO
   backend, update this status file as work progresses, and run the hardware
   test plan.

## Android receiver (future, not started)

X32 Monitor must receive the documented stream, play stereo through tablet
audio/headphones, and continue playback in the background using an Android
Foreground Service with a persistent notification. It must handle battery
optimization and lifecycle restrictions, use a stable jitter/playback buffer,
and recover from packet and sender interruptions. No Android application code
has been started.
