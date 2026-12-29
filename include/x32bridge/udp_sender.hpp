#pragma once

#include "protocol.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <string>

namespace x32bridge {

class UdpSender {
public:
    UdpSender();
    ~UdpSender();

    UdpSender(const UdpSender&) = delete;
    UdpSender& operator=(const UdpSender&) = delete;

    bool open(const std::string& address, std::uint16_t port);
    void close();
    bool send(std::span<const std::byte> packet);
    bool is_open() const noexcept;

private:
    class Implementation;
    Implementation* implementation_;
};

} // namespace x32bridge
