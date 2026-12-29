#include "x32bridge/protocol.hpp"

#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <span>

namespace {

void test_packet_layout() {
    std::array<x32bridge::StereoFrame, x32bridge::kFramesPerPacket> frames{};
    frames[0] = {8388607, -8388608};
    frames[1] = {1, -1};

    std::array<std::byte, x32bridge::kPacketSize> packet{};
    assert(x32bridge::encode_packet(
        std::span<const x32bridge::StereoFrame>(frames),
        0x0123456789abcdefULL,
        42,
        466,
        packet));

    x32bridge::PacketHeader header{};
    std::span<const std::byte> payload;
    assert(x32bridge::decode_header(packet, header, payload));

    assert(header.magic == 0x58333242u);
    assert(header.version == 1);
    assert(header.packet_type == 1);
    assert(header.header_size == 40);
    assert(header.stream_id == 0x0123456789abcdefULL);
    assert(header.sequence == 42);
    assert(header.first_sample == 466);
    assert(header.sample_rate == 48000);
    assert(header.channel_count == 2);
    assert(header.sample_format == 1);
    assert(header.frames_per_packet == 233);
    assert(header.payload_size == 1398);
    assert(header.flags == 0);
    assert(payload.size() == 1398);

    assert(payload[0] == std::byte{0xff});
    assert(payload[1] == std::byte{0xff});
    assert(payload[2] == std::byte{0x7f});
    assert(payload[3] == std::byte{0x00});
    assert(payload[4] == std::byte{0x00});
    assert(payload[5] == std::byte{0x80});
}

void test_rejects_bad_packet() {
    std::array<std::byte, x32bridge::kPacketSize> packet{};
    x32bridge::PacketHeader header{};
    std::span<const std::byte> payload;
    assert(!x32bridge::decode_header(packet, header, payload));

    packet.fill(std::byte{0});
    packet[0] = std::byte{'X'};
    packet[1] = std::byte{'3'};
    packet[2] = std::byte{'2'};
    packet[3] = std::byte{'B'};
    assert(!x32bridge::decode_header(packet, header, payload));
}

} // namespace

int main() {
    test_packet_layout();
    test_rejects_bad_packet();
    std::cout << "protocol_tests: ok\n";
    return 0;
}
