#pragma once

#include "audio_ring.hpp"
#include "udp_sender.hpp"

#include <atomic>
#include <array>
#include <cstdint>
#include <string>
#include <thread>

namespace x32bridge {

class NetworkWorker {
public:
    NetworkWorker(StereoRingBuffer<8192>& ring,
                  std::string address,
                  std::uint16_t port);
    ~NetworkWorker();

    bool start();
    void stop();

    std::uint64_t packets_sent() const noexcept;
    std::uint64_t send_errors() const noexcept;
    std::uint64_t stream_id() const noexcept;
    bool running() const noexcept;

private:
    void run();

    StereoRingBuffer<8192>& ring_;
    std::string address_;
    std::uint16_t port_;
    UdpSender sender_;
    std::thread thread_;
    std::atomic<bool> running_{false};
    std::atomic<bool> stop_requested_{false};
    std::atomic<std::uint64_t> packets_sent_{0};
    std::atomic<std::uint64_t> send_errors_{0};
    std::uint64_t stream_id_{0};
};

} // namespace x32bridge
