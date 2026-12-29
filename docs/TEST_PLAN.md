# Test plan

## Principles

No hardware or performance claim is accepted without recorded test conditions
and evidence. Run tests with the actual X32, X-USB, Windows PC, router, Wi-Fi,
tablet, driver, and Mixing Station where applicable. Record firmware and driver
versions, sample/buffer settings, network topology, test duration, and
observable results. Never change live console routing without operator
approval and a restoration plan.

## Test matrix

| Area | Procedure | Evidence / pass condition |
| --- | --- | --- |
| X-USB driver detection | Confirm the card and vendor driver are installed and visible on the target Windows PC. | Record hardware/driver identity and version; no device/driver error. |
| ASIO enumeration | Enumerate the device, inputs, sample rates, sample types, and supported buffers. | Device opens repeatedly; exact reported capabilities recorded. |
| Card Out source and mapping | Follow `AUDIO_ROUTING.md`; inspect current routing before any change and safely trace candidate inputs. | Exact Monitor L/R source, card indices, ASIO indices, and left/right order confirmed; existing users unaffected or routing restored. |
| ASIO pair selection and capture | Enumerate driver inputs, select a stereo pair in X32 Bridge, and compare its signal to the intended X32 source. | The selected input pair is transmitted in the configured L/R order; record the chosen ASIO names/indices and source evidence. |
| Stop-before-change behavior | Attempt pair selection during playback, stop, choose a different pair, and restart. | Pair controls are unavailable while running; the next run uses the newly selected pair. |
| Audio quality | Listen on headphones and inspect levels for silence, clipping, channel swap, distortion, crackles, and artifacts at representative levels. | No unexplained artifacts during test; record levels and any limitation. |
| Latency | Measure console monitor change/input to audible tablet output using a repeatable electrical/acoustic loopback method and high-resolution recording. Repeat over buffer/network settings. | Report method, sample count, percentiles/range, and settings; make no target claim before data. |
| ASIO buffer sweep | Test 64, 128, and 256 samples where supported. Include repeated starts and sustained operation. | Record support, callback/xrun/overflow behavior, CPU, memory, and measured end-to-end latency for each. |
| Packet loss and reordering | Use controlled local-network impairment where safely available; inspect receiver sequence/sample counters and playback. | Loss/reorder/duplicate/late events detected and counted; bounded playback behavior matches protocol. |
| Wi-Fi stability | Test at normal tablet location, different signal conditions, and expected router load. | Record packet loss, jitter, interruptions, and audible results; identify acceptable operating conditions empirically. |
| Long-duration operation | Run an uninterrupted stream for an agreed soak duration (initial target: at least 4 hours, subject to available test time). | No unreported stop, growing memory use, unrecovered audio failure, or unexplained resource trend; record events and resource samples. |
| CPU and memory | Measure idle, streaming, GUI interaction, and stress/network conditions. | Record process CPU/memory and system conditions; verify bounded memory and no callback-induced spikes/xruns. |
| Mixing Station coexistence | Operate Mixing Station and X32 Bridge concurrently while observing existing console/card uses. | Mixing Station remains responsive; X32 Bridge neither sends control changes nor disrupts existing routing/recording/playback. |
| Network interruption/recovery | Disconnect Wi-Fi or Ethernet briefly and for an extended period, then restore connectivity; restart sender as a separate case. | Failure is visible; audio does not block capture; receiver mutes/recovers as specified; new stream ID resets state after sender restart. |
| Start/stop and device loss | Repeatedly start/stop; close or disconnect the audio device where safe; restart it. | No deadlock or resource leak; errors are surfaced and retry/recovery is documented. |

## Latency measurement guidance

Measure actual end-to-end latency rather than adding nominal ASIO and packet
buffer durations. Use a repeatable event visible at the X32 monitor output and
record the headphone output at the tablet with a synchronized or common-clock
measurement method. Document clock alignment and measurement uncertainty.
Repeat trials and report distribution, not only the best result. Compare all
buffer settings and jitter targets that remain stable; do not reduce buffering
if it causes dropouts.

## Test record template

For each hardware run, record:

- Date, operator, hardware model/firmware, X-USB and ASIO driver versions.
- Windows build, compiler/build configuration, and application revision.
- X32 sample rate, routing snapshot, verified card and ASIO input mapping.
- ASIO buffer size/sample type and network packet/jitter-buffer settings.
- Router model/settings, PC connection, tablet model/Android version, Wi-Fi
  signal/location, and whether other network traffic was present.
- Test duration; CPU, memory, xrun, overflow, packet-loss/reorder, and recovery
  observations.
- Audio-quality findings and measured latency method/results.
- Routing changes made and confirmation of restoration or operator approval.
- Pass/fail, limitations, and follow-up work.

Hardware-dependent tests remain pending until the physical setup is available.
