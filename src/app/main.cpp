#include "x32bridge/audio_capture.hpp"
#include "x32bridge/protocol.hpp"

#include <charconv>
#include <cstdint>
#include <iostream>
#include <string_view>

namespace {

bool parse_port(std::string_view text, std::uint16_t& port) {
    unsigned value = 0;
    const char* begin = text.data();
    const char* end = begin + text.size();
    auto result = std::from_chars(begin, end, value);
    if (result.ec != std::errc{} || result.ptr != end || value > 65535) {
        return false;
    }
    port = static_cast<std::uint16_t>(value);
    return true;
}

void print_usage() {
    std::cout
        << "X32 Bridge prototype\n"
        << "Usage:\n"
        << "  x32bridge --enumerate\n"
        << "  x32bridge --host <IPv4> --port <port>\n\n"
        << "The ASIO backend is intentionally unavailable until the X-USB\n"
        << "driver, X32 Card Out mapping, and ASIO input channels are verified.\n";
}

} // namespace

int main(int argc, char** argv) {
    std::string_view host;
    std::uint16_t port = x32bridge::kDefaultUdpPort;

    for (int i = 1; i < argc; ++i) {
        const std::string_view argument = argv[i];
        if (argument == "--enumerate") {
            x32bridge::UnavailableAudioCapture capture;
            const auto devices = capture.enumerate_devices();
            std::cout << "ASIO implementation not connected.\n";
            std::cout << "Verified X-USB ASIO devices: " << devices.size() << "\n";
            return 0;
        }
        if (argument == "--host" && i + 1 < argc) {
            host = argv[++i];
        } else if (argument == "--port" && i + 1 < argc) {
            if (!parse_port(argv[++i], port)) {
                std::cerr << "Invalid UDP port.\n";
                return 2;
            }
        } else if (argument == "--help" || argument == "-h") {
            print_usage();
            return 0;
        } else {
            std::cerr << "Unknown or incomplete argument: " << argument << "\n";
            print_usage();
            return 2;
        }
    }

    if (host.empty()) {
        print_usage();
        return 2;
    }

    x32bridge::UnavailableAudioCapture capture;
    if (!capture.start()) {
        std::cerr
            << "No verified ASIO capture backend is configured. "
            << "Hardware mapping and ASIO integration are pending.\n";
        return 3;
    }

    std::cout << "Host=" << host << " Port=" << port << "\n";
    return 0;
}
