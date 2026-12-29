#include "x32bridge/protocol.hpp"

#include <algorithm>
#include <cstring>

namespace {

void write_u16_be(std::byte* destination, std::uint16_t value) noexcept {
    destination[0] = static_cast<std::byte>(value >> 8);
    destination[1] = static_cast<std::byte>(value & 0xffu);
}

void write_u32_be(std::byte* destination, std::uint32_t value) noexcept {
    destination[0] = static_cast<std::byte>(value >> 24);
    destination[1] = static_cast<std::byte>(value >> 16);
    destination[2] = static_cast<std::byte>(value >> 8);
    destination[3] = static_cast<std::byte>(value & 0xffu);
}

void write_u64_be(std::byte* destination, std::uint64_t value) noexcept {
    for (int i = 7; i >= 0; --i) {
        destination[7 - i] = static_cast<std::byte>(value >> (i * 8));
    }
}

std::uint16_t read_u16_be(std::span<const std::byte> source, std::size_t offset) noexcept {
    return static_cast<std::uint16_t>(
        (static_cast<std::uint16_t>(source[offset]) << 8)
        | static_cast<std::uint16_t>(source[offset + 1]));
}

std::uint32_t read_u32_be(std::span<const std::byte> source, std::size_t offset) noexcept {
    return (static_cast<std::uint32_t>(source[offset]) << 24)
         | (static_cast<std::uint32_t>(source[offset + 1]) << 16)
         | (static_cast<std::uint32_t>(source[offset + 2]) << 8)
         | static_cast<std::uint32_t>(source[offset + 3]);
}

std::uint64_t read_u64_be(std::span<const std::byte> source, std::size_t offset) noexcept {
    std::uint64_t value = 0;
    for (std::size_t i = 0; i < 8; ++i) {
        value = (value << 8) | static_cast<std::uint64_t>(source[offset + i]);
    }
    return value;
}

void write_s24(std::byte* destination, std::int32_t value) noexcept {
    value = std::clamp(value, -8388608, 8388607);
    std::uint32_t encoded =
        value < 0 ? (static_cast<std::uint32_t>(value) & 0x00ffffffu)
                  : static_cast<std::uint32_t>(value);
    destination[0] = static_cast<std::byte>(encoded & 0xffu);
    destination[1] = static_cast<std::byte>((encoded >> 8) & 0xffu);
    destination[2] = static_cast<std::byte>((encoded >> 16) & 0xffu);
}

} // namespace

namespace x32bridge {

bool encode_packet(
    std::span<const StereoFrame> frames,
    std::uint64_t stream_id,
    std::uint32_t sequence,
    std::uint64_t first_sample,
    std::span<std::byte, kPacketSize> output) {
    if (frames.size() != kFramesPerPacket) {
        return false;
    }

    std::byte* packet = output.data();
    packet[0] = std::byte{'X'};
    packet[1] = std::byte{'3'};
    packet[2] = std::byte{'2'};
    packet[3] = std::byte{'B'};
    packet[4] = static_cast<std::byte>(kProtocolVersion);
    packet[5] = std::byte{1};
    write_u16_be(packet + 6, kProtocolHeaderSize);
    write_u64_be(packet + 8, stream_id);
    write_u32_be(packet + 16, sequence);
    write_u64_be(packet + 20, first_sample);
    write_u32_be(packet + 28, kSampleRate);
    packet[32] = static_cast<std::byte>(kChannelCount);
    packet[33] = static_cast<std::byte>(kSampleFormatS24LittleEndian);
    write_u16_be(packet + 34, kFramesPerPacket);
    write_u16_be(packet + 36, kPayloadSize);
    write_u16_be(packet + 38, 0);

    std::byte* payload = packet + kProtocolHeaderSize;
    for (std::size_t i = 0; i < kFramesPerPacket; ++i) {
        write_s24(payload + i * 6, frames[i].left);
        write_s24(payload + i * 6 + 3, frames[i].right);
    }
    return true;
}

bool decode_header(
    std::span<const std::byte> packet,
    PacketHeader& header,
    std::span<const std::byte>& payload) {
    if (packet.size() < kProtocolHeaderSize) {
        return false;
    }

    header.magic = read_u32_be(packet, 0);
    if (header.magic != kProtocolMagic) {
        return false;
    }

    header.version = static_cast<std::uint8_t>(packet[4]);
    header.packet_type = static_cast<std::uint8_t>(packet[5]);
    header.header_size = read_u16_be(packet, 6);
    header.stream_id = read_u64_be(packet, 8);
    header.sequence = read_u32_be(packet, 16);
    header.first_sample = read_u64_be(packet, 20);
    header.sample_rate = read_u32_be(packet, 28);
    header.channel_count = static_cast<std::uint8_t>(packet[32]);
    header.sample_format = static_cast<std::uint8_t>(packet[33]);
    header.frames_per_packet = read_u16_be(packet, 34);
    header.payload_size = read_u16_be(packet, 36);
    header.flags = read_u16_be(packet, 38);

    if (header.version != kProtocolVersion
        || header.packet_type != 1
        || header.header_size != kProtocolHeaderSize
        || header.sample_rate != kSampleRate
        || header.channel_count != kChannelCount
        || header.sample_format != kSampleFormatS24LittleEndian
        || header.frames_per_packet != kFramesPerPacket
        || header.payload_size != kPayloadSize
        || header.flags != 0
        || packet.size() != kPacketSize) {
        return false;
    }

    payload = packet.subspan(kProtocolHeaderSize);
    return true;
}

} // namespace x32bridge
