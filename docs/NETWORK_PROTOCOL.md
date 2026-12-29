# X32 Bridge UDP protocol (proposal)

## Status and goals

This is a proposed, implementation-independent version 1 wire format for one
Windows sender and one Android receiver on a trusted local network. It is
specified so the receiver can be implemented independently. It has not yet
been implemented or exercised on a network; field choices may change only
through an explicit protocol revision and documentation update.

Goals: low overhead, bounded packet size, detection of loss/reordering/
duplicates/restarts, and enough timing information to reconstruct a continuous
audio timeline. UDP is intentionally used without retransmission. Do not expose
the stream directly to the public internet.

## Transport and audio format

- Transport: UDP unicast, one configured receiver address.
- Provisional default destination port: UDP 50000; make it configurable. This
  is an application proposal, not a registered port or verified availability.
- Sample rate: 48,000 frames/second.
- Channels: 2, in left then right order.
- Samples: signed two's-complement packed 24-bit little-endian (S24LE), no
  padding; 3 bytes per channel sample.
- Packet payload: 233 stereo frames = 1,398 bytes, about 4.854 ms of audio.
- Application header: 40 bytes, so the application/UDP payload is 1,438 bytes.
  With standard IPv4 or IPv6 headers this is about 1,466 or 1,486 bytes
  respectively, below a 1,500-byte IP MTU. VPNs, tunnels, or smaller link MTUs
  may require a smaller packet and must be tested.
- PCM payload bitrate: 2.304 Mbit/s, excluding protocol and link overhead.

Do not vary fields per packet silently. Version 1 senders use the format above;
future formats require a compatible explicit version/capability mechanism.

## Version 1 datagram layout

All multi-byte header integers are unsigned big-endian. Header length is fixed
at 40 bytes for version 1. Payload sample bytes are the exception: packed
S24LE. Offsets are from the beginning of the UDP payload.

| Offset | Bytes | Field | Version 1 meaning |
| ---: | ---: | --- | --- |
| 0 | 4 | Magic | ASCII `X32B` |
| 4 | 1 | Version | `1` |
| 5 | 1 | Packet type | `1` = audio |
| 6 | 2 | Header length | `40` |
| 8 | 8 | Stream ID | Random nonzero 64-bit value for each sender process/stream start |
| 16 | 4 | Sequence number | Starts at 0; increments once per audio datagram modulo 2^32 |
| 20 | 8 | First sample counter | Index of the first stereo frame in this packet, starting at 0 |
| 28 | 4 | Sample rate | `48000` frames/s |
| 32 | 1 | Channel count | `2` |
| 33 | 1 | Sample format | `1` = signed packed 24-bit little-endian |
| 34 | 2 | Frames per packet | `233` |
| 36 | 2 | Payload length | `1398` bytes |
| 38 | 2 | Flags | Must be `0` in version 1; reject nonzero values |
| 40 | 1398 | Audio payload | 233 frames × L(3 bytes) × R(3 bytes) |

Each sample is 24-bit two's-complement. The least significant byte is sent
first. Example frame order is `L0[3] R0[3] L1[3] R1[3] ...`.

Version 1 receivers must validate the magic, version, type, header length,
format, channel count, sample rate, frame count, payload length, and zero flags
before using a datagram. Reject malformed or unsupported datagrams; do not
treat them as audio.

## Sequence, timeline, and stream identity

- `sequence` increments for every transmitted audio packet and wraps modulo
  2^32. Compare with wrap-aware arithmetic; do not use ordinary integer sorting
  across wrap.
- `first_sample_counter` is a 64-bit count of stereo frames since the start of
  this stream. For normal consecutive packets it advances by 233. It is the
  authoritative audio timeline for detecting sample gaps, even when sequence
  numbers wrap.
- One `stream_id` identifies one sender run. Generate a new random nonzero
  value when a sender process starts a new stream. It is an identifier, not an
  authentication token.
- A receiver seeing a new stream ID treats it as a sender restart/new stream:
  discard the old reorder/jitter state, reset sequence and sample expectations,
  and begin buffering the new stream. Do not combine timelines from different
  stream IDs.
- A sequence gap with a corresponding sample-counter gap indicates one or more
  missing audio datagrams. A sequence gap with no sample gap, or a repeated
  sequence/sample range, is malformed or duplicate data and must not be played
  twice. A lower sequence received after a higher one may be a reordered packet
  within the same stream; hold it only until the playout deadline.

## Receiver behavior

1. Accept only packets matching the configured sender/network policy and valid
   version 1 layout.
2. Reorder a bounded number of packets before playout. Discard duplicates and
   packets that arrive after their sample range has already been played.
3. Use sample counters and the receiver's monotonic clock to map the incoming
   sample timeline to playout. Do not assume sender and tablet wall clocks are
   synchronized; the sample counter is relative to stream start.
4. Maintain a bounded jitter buffer. Start with an experimentally configurable
   target such as 20 ms (about four packets), then measure alternatives against
   end-to-end latency and Wi-Fi stability. This is a tuning starting point, not
   a guaranteed delay or requirement.
5. At a missing-packet playout deadline, do not wait indefinitely or retransmit.
   For the first receiver prototype, insert silence for missing frames and
   increment loss counters. More advanced concealment is deferred until
   listening tests justify it.
6. Detect interruption from lack of valid packets. A provisional 250 ms
   inactivity threshold may be evaluated and tuned; it is not a measured
   requirement. On timeout, report/mute the stream and continue to allow
   recovery. On a new stream ID, reset the stream state.
7. Expose packet loss, reordering, duplicates, late drops, interruption, and
   sender restarts to diagnostics. Audio playback must not be blocked by UI or
   logging.

The jitter target, packet deadline, recovery fade/mute behavior, and exact
interruption threshold must be validated on the actual router/tablet. Maintain
bounded memory and bound all reorder/late-packet handling.

## Sender behavior

- Packetize frames on the network worker, not in the ASIO callback.
- Preserve sample-counter continuity across normal packet assembly.
- On local capture loss/overflow, make the missing range observable and apply
  the explicitly chosen gap policy. Do not silently resend stale frames.
- Handle socket errors outside the callback and report them to application
  status. Do not block audio capture on network sends.
- Configured destination IP and port are required for the initial MVP; LAN
  discovery and control handshakes are not part of version 1.

## Compatibility, integrity, and security

The magic, version, fixed header length, explicit format identifiers, and
reserved fields permit future protocol evolution. A change to sample layout,
packet semantics, or required fields needs a new protocol version or an
explicitly compatible extension. Keep receiver parsing independent from the
Windows sender implementation and maintain protocol test vectors as soon as
code exists.

UDP's network checksum is not end-to-end authentication. Version 1 has no
encryption, authentication, handshake, or congestion control. Use only on a
trusted private LAN and configure sender/receiver addresses to limit unintended
playback. Do not forward the UDP port from the internet.
