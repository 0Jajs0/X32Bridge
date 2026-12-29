#pragma once

#include "audio_ring.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace x32bridge {

inline constexpr std::uint32_t kProtocolMagic = 0x58333242u;
inline constexpr std::uint8_t kProtocolVersion = 1;
inline constexpr std::uint16_t kProtocolHeaderSize = 40;
inline constexpr std::uint32_t kSampleRate = 48000;
inline constexpr std::uint8_t kChannelCount = 2;
inline constexpr std::uint8_t kSampleFormatS24LittleEndian = 1;
inline constexpr std::uint16_t kFramesPerPacket = 233;
inline constexpr std::uint16_t kPayloadSize = kFramesPerPacket * 6;
inline constexpr std::size_t kPacketSize = kProtocolHeaderSize + kPayloadSize;
inline constexpr std::uint16_t kDefaultUdpPort = 50000;

struct PacketHeader {
    std::uint32_t magic;
    std::uint8_t version;
    std::uint8_t packet_type;
    std::uint16_t header_size;
    std::uint64_t stream_id;
    std::uint32_t sequence;
    std::uint64_t first_sample;
    std::uint32_t sample_rate;
    std::uint8_t channel_count;
    std::uint8_t sample_format;
    std::uint16_t frames_per_packet;
    std::uint16_t payload_size;
    std::uint16_t flags;
};

bool encode_packet(
    std::span<const StereoFrame> frames,
    std::uint64_t stream_id,
    std::uint32_t sequence,
    std::uint64_t first_sample,
    std::span<std::byte, kPacketSize> output);

bool decode_header(
    std::span<const std::byte> packet,
    PacketHeader& header,
    std::span<const std::byte>& payload);

} // namespace x32bridge
