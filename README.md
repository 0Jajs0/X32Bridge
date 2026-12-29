# X32 Bridge

X32 Bridge is a planned Windows application that captures the Behringer X32's
Monitor L/R signal through its X-USB expansion card and sends stereo audio over
the local network to a separate Android application, **X32 Monitor**. The
intended use is private headphone monitoring on a tablet while the musician or
engineer continues to control the console with Mixing Station.

X32 Bridge does not select X32 channels, detect SOLO, change console routing,
or replace Mixing Station. The user chooses a stereo pair from the available
X-USB ASIO inputs, then starts the stream. To choose another pair, stop the
stream first. Mixing Station remains independent and may control what signal
the console sends to the selected inputs.

## Hardware and network

- Windows 11 PC connected to the router by Ethernet (LAN port 2).
- Behringer X32 with an X-USB expansion card connected to the same router
  (LAN port 1).
- One Android tablet on the router's Wi-Fi network.
- Headphones connected to the tablet.
- Behringer X-USB ASIO driver installed on Windows.

The first version is limited to one tablet and unicast UDP. Analog capture,
multicast, multi-client support, and P16 routing as a substitute for the
selected X-USB inputs are out of scope. X32 Bridge selects ASIO inputs, not X32
channels.

## Proposed architecture

The Windows application is planned in C++20 with CMake. Native ASIO capture
feeds a preallocated lock-free SPSC buffer; a separate network thread packetizes
and sends audio. A Qt 6 GUI is a proposed option and must remain independent
from the real-time audio path. Initial audio evaluation is stereo 48 kHz,
packed 24-bit PCM over UDP. These are design directions, not measured or
hardware-verified results.

The supplied screenshot and user's clarification indicate `Aux out 1-6/Mon`
is selected for Card Out 1-8. Which ASIO inputs carry the desired stereo signal
remains **unverified** and is intended to be selected by the user. Do not
change console routing during verification. See
[AUDIO_ROUTING.md](docs/AUDIO_ROUTING.md).

## Status

The portable protocol, lock-free ring-buffer, network sender, and network-worker
foundations are implemented and unit-tested. The X-USB ASIO backend is not yet
connected, so no hardware capture or latency claim is made. X32 Monitor is not
implemented. The next milestone is physical X32/X-USB routing and ASIO channel
verification before enabling hardware capture.

## Documentation

- [Specification](docs/SPECIFICATION.md) — requirements, decisions, scope, and
  constraints.
- [Architecture](docs/ARCHITECTURE.md) — Windows components, real-time and
  network threads, and data flow.
- [Audio routing](docs/AUDIO_ROUTING.md) — X32 routing candidate and
  verification procedure.
- [Network protocol](docs/NETWORK_PROTOCOL.md) — version 1 UDP packet format
  and receiver behavior.
- [Windows build](docs/BUILD_WINDOWS.md) — proposed development environment
  and future build process.
- [Test plan](docs/TEST_PLAN.md) — hardware, audio, network, and endurance
  validation.
- [Development status](docs/DEVELOPMENT_STATUS.md) — completed work, risks,
  open questions, and next steps.
- [Agent instructions](AGENTS.md) — required reading and contribution rules
  for future coding agents.
- [Changelog](CHANGELOG.md) — project milestones and notable decisions.
