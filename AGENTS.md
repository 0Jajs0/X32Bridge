# Instructions for AI coding agents

Before coding, read `README.md`, `CHANGELOG.md`, and the relevant documents in
`docs/`. For work affecting architecture, routing, protocol, or build choices,
read all of `docs/` and check `docs/DEVELOPMENT_STATUS.md`.

## Project invariants

- X32 Bridge is the Windows sender; X32 Monitor is a separate future Android
  receiver. Do not combine the applications or start Android implementation
  in the Windows project.
- Mixing Station remains the console control surface. The X32 Bridge user
  selects an ASIO stereo input pair, starts the stream, and must stop before
  changing pairs. Do not add X32 channel selection or SOLO detection, and do
  not change the X32's routing from the application.
- Capture the user-selected X-USB ASIO inputs. Do not substitute analog capture
  or P16 routing without a documented, technically justified decision.
- The MVP supports one Android receiver using unicast. Do not add multicast or
  multi-client behavior.
- Never assume card channels 7-8 or any ASIO channel mapping until verified
  using the procedure in `docs/AUDIO_ROUTING.md`.
- Keep the ASIO callback real-time safe: no allocation, network or file I/O,
  blocking waits, mutexes, or unpredictable work. Transfer audio through
  preallocated storage to a non-real-time worker.
- Keep GUI work off the audio callback and avoid coupling audio-engine
  components to GUI code.
- Do not claim latency, audio quality, dropout resistance, or hardware
  compatibility without recording the test conditions and results.

## Change process

- Do not silently change an architectural or protocol decision. Explain the
  reason, document the decision and its consequences, and update affected
  documents before or with the code change.
- Avoid unnecessary dependencies. Verify dependency availability, licensing,
  and versions before adopting them; do not add dependencies solely for
  convenience.
- Follow existing project conventions and keep changes scoped.
- Add focused tests for new or corrected behavior. Run relevant tests and
  report exactly what was and was not tested before claiming something works.
- Clearly label assumptions, proposals, and measured or verified facts.
- Update `docs/DEVELOPMENT_STATUS.md` whenever project status, risks, unresolved
  questions, or next steps change. Update `CHANGELOG.md` for notable milestones.
- Do not commit generated binaries, local build output, IDE state, machine-
  specific settings, or secrets.
