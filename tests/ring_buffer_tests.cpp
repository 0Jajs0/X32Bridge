#include "x32bridge/audio_ring.hpp"

#include <cassert>
#include <cstdint>
#include <iostream>

namespace {

void test_fifo() {
    x32bridge::StereoRingBuffer<4> ring;

    for (std::int32_t i = 0; i < 3; ++i) {
        assert(ring.try_push({i, -i}));
    }

    for (std::int32_t i = 0; i < 3; ++i) {
        x32bridge::StereoFrame frame{};
        assert(ring.try_pop(frame));
        assert(frame.left == i);
        assert(frame.right == -i);
    }

    x32bridge::StereoFrame frame{};
    assert(!ring.try_pop(frame));
}

void test_full_and_drop_count() {
    x32bridge::StereoRingBuffer<4> ring;
    assert(ring.try_push({1, 2}));
    assert(ring.try_push({3, 4}));
    assert(ring.try_push({5, 6}));
    assert(!ring.try_push({7, 8}));
    assert(ring.dropped_frames() == 1);

    x32bridge::StereoFrame frame{};
    assert(ring.try_pop(frame));
    assert(ring.try_push({7, 8}));
    assert(ring.try_pop(frame));
    assert(frame.left == 3);
}

} // namespace

int main() {
    test_fifo();
    test_full_and_drop_count();
    std::cout << "ring_buffer_tests: ok\n";
    return 0;
}
