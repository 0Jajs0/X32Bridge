#include "x32bridge/network_worker.hpp"

#include <array>
#include <chrono>
#include <random>
#include <utility>

namespace x32bridge {

namespace {

std::uint64_t make_stream_id() {
    std::random_device random;
    std::uint64_t high = random();
    std::uint64_t low = random();
    std::uint64_t value = (high << 32) | low;
    return value == 0 ? 1 : value;
}

} // namespace

NetworkWorker::NetworkWorker(StereoRingBuffer<8192>& ring,
                             std::string address,
                             std::uint16_t port)
    : ring_(ring),
      address_(std::move(address)),
      port_(port),
      stream_id_(make_stream_id()) {}

NetworkWorker::~NetworkWorker() {
    stop();
}

bool NetworkWorker::start() {
    if (running_.load(std::memory_order_acquire)) {
        return true;
    }
    stop_requested_.store(false, std::memory_order_release);
    if (!sender_.open(address_, port_)) {
        return false;
    }
    running_.store(true, std::memory_order_release);
    thread_ = std::thread([this]() { run(); });
    return true;
}

void NetworkWorker::stop() {
    if (!running_.load(std::memory_order_acquire)) {
        sender_.close();
        return;
    }
    stop_requested_.store(true, std::memory_order_release);
    if (thread_.joinable()) {
        thread_.join();
    }
    sender_.close();
    running_.store(false, std::memory_order_release);
}

std::uint64_t NetworkWorker::packets_sent() const noexcept {
    return packets_sent_.load(std::memory_order_relaxed);
}

std::uint64_t NetworkWorker::send_errors() const noexcept {
    return send_errors_.load(std::memory_order_relaxed);
}

std::uint64_t NetworkWorker::stream_id() const noexcept {
    return stream_id_;
}

bool NetworkWorker::running() const noexcept {
    return running_.load(std::memory_order_acquire);
}

void NetworkWorker::run() {
    std::array<StereoFrame, kFramesPerPacket> frames{};
    std::size_t frame_count = 0;
    std::uint32_t sequence = 0;
    std::uint64_t first_sample = 0;

    while (!stop_requested_.load(std::memory_order_acquire)) {
        StereoFrame frame{};
        if (ring_.try_pop(frame)) {
            frames[frame_count++] = frame;
            if (frame_count == kFramesPerPacket) {
                std::array<std::byte, kPacketSize> packet{};
                if (encode_packet(
                        std::span<const StereoFrame>(frames),
                        stream_id_,
                        sequence,
                        first_sample,
                        packet)) {
                    if (sender_.send(packet)) {
                        packets_sent_.fetch_add(1, std::memory_order_relaxed);
                    } else {
                        send_errors_.fetch_add(1, std::memory_order_relaxed);
                    }
                }
                ++sequence;
                first_sample += kFramesPerPacket;
                frame_count = 0;
            }
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    }
}

} // namespace x32bridge
