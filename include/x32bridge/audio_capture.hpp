#pragma once

#include "audio_ring.hpp"

#include <string>
#include <vector>

namespace x32bridge {

struct CaptureDeviceInfo {
    std::string name;
    std::string identifier;
};

class AudioCapture {
public:
    virtual ~AudioCapture() = default;

    virtual std::vector<CaptureDeviceInfo> enumerate_devices() const = 0;
    virtual bool open(const CaptureDeviceInfo& device,
                      std::uint32_t left_channel,
                      std::uint32_t right_channel) = 0;
    virtual bool start() = 0;
    virtual void stop() = 0;
};

class UnavailableAudioCapture final : public AudioCapture {
public:
    std::vector<CaptureDeviceInfo> enumerate_devices() const override;
    bool open(const CaptureDeviceInfo&, std::uint32_t, std::uint32_t) override;
    bool start() override;
    void stop() override;
};

} // namespace x32bridge
