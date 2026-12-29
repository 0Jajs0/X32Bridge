# Changelog

All notable project milestones are recorded here.

## Unreleased

- Added a C++20 project foundation with a lock-free SPSC stereo ring, version
  1 UDP packet codec, cross-platform UDP sender, dedicated network worker, and
  unavailable-ASIO hardware abstraction.
- Added focused ring-buffer and protocol unit tests.
- Added a minimal command-line entry point that reports ASIO backend status.
- Recorded the supplied X32 Card Outs screenshot and user clarification:
  Out 1-8 is set to `Aux out 1-6/Mon`; exact card/ASIO channel mapping remains
  unverified.

- Established the initial X32 Bridge specification, architecture, routing
  verification procedure, UDP protocol proposal, Windows build notes, test
  plan, and agent instructions.
- Recorded that Monitor L/R card-channel mapping and all runtime performance
  characteristics remain unverified on hardware.
