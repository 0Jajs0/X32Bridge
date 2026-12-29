#pragma once

#include <atomic>
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>

namespace x32bridge {

struct StereoFrame {
    std::int32_t left;
    std::int32_t right;
};

template <std::size_t Capacity>
class StereoRingBuffer {
    static_assert(Capacity >= 2, "Stereo ring capacity must be at least two");
    static_assert((Capacity & (Capacity - 1)) == 0,
                  "Stereo ring capacity must be a power of two");

public:
    StereoRingBuffer() : write_index_(0), read_index_(0), dropped_frames_(0) {}

    bool try_push(const StereoFrame& frame) noexcept {
        const std::size_t write = write_index_.load(std::memory_order_relaxed);
        const std::size_t next = (write + 1) & (Capacity - 1);
        const std::size_t read = read_index_.load(std::memory_order_acquire);
        if (next == read) {
            dropped_frames_.fetch_add(1, std::memory_order_relaxed);
            return false;
        }
        storage_[write] = frame;
        write_index_.store(next, std::memory_order_release);
        return true;
    }

    std::size_t try_push(const StereoFrame* frames, std::size_t frame_count) noexcept {
        std::size_t accepted = 0;
        for (std::size_t i = 0; i < frame_count; ++i) {
            if (!try_push(frames[i])) {
                break;
            }
            ++accepted;
        }
        return accepted;
    }

    bool try_pop(StereoFrame& frame) noexcept {
        const std::size_t read = read_index_.load(std::memory_order_relaxed);
        const std::size_t write = write_index_.load(std::memory_order_acquire);
        if (read == write) {
            return false;
        }
        frame = storage_[read];
        read_index_.store((read + 1) & (Capacity - 1), std::memory_order_release);
        return true;
    }

    std::uint64_t dropped_frames() const noexcept {
        return dropped_frames_.load(std::memory_order_relaxed);
    }

private:
    alignas(64)
        std::atomic<std::size_t> write_index_;
    alignas(64)
        std::atomic<std::size_t> read_index_;
    alignas(64)
        std::atomic<std::uint64_t> dropped_frames_;
    std::array<StereoFrame, Capacity> storage_;
};

} // namespace x32bridge
