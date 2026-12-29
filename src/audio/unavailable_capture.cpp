#include "x32bridge/audio_capture.hpp"

namespace x32bridge {

std::vector<CaptureDeviceInfo> UnavailableAudioCapture::enumerate_devices() const {
    return {};
}

bool UnavailableAudioCapture::open(const CaptureDeviceInfo&,
                                   std::uint32_t,
                                   std::uint32_t) {
    return false;
}

bool UnavailableAudioCapture::start() {
    return false;
}

void UnavailableAudioCapture::stop() {}

} // namespace x32bridge
