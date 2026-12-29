#include "x32bridge/udp_sender.hpp"

#include <array>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace x32bridge {

class UdpSender::Implementation {
public:
#ifdef _WIN32
    using SocketHandle = SOCKET;
    static inline constexpr SocketHandle invalid_socket = INVALID_SOCKET;
#else
    using SocketHandle = int;
    static inline constexpr SocketHandle invalid_socket = -1;
#endif

    Implementation() {
#ifdef _WIN32
        WSADATA data{};
        started_ = WSAStartup(MAKEWORD(2, 2), &data) == 0;
#else
        started_ = true;
#endif
    }

    ~Implementation() {
        close();
#ifdef _WIN32
        if (started_) {
            WSACleanup();
        }
#endif
    }

    bool open(const std::string& address, std::uint16_t port) {
        if (!started_) {
            return false;
        }
        close();

        socket_ = ::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (socket_ == invalid_socket) {
            return false;
        }

        sockaddr_in destination{};
        destination.sin_family = AF_INET;
        destination.sin_port = htons(port);
        if (inet_pton(AF_INET, address.c_str(), &destination.sin_addr) != 1) {
            close();
            return false;
        }

        destination_ = destination;
        destination_ready_ = true;
        return true;
    }

    void close() {
        if (socket_ != invalid_socket) {
#ifdef _WIN32
            closesocket(socket_);
#else
            ::close(socket_);
#endif
            socket_ = invalid_socket;
        }
        destination_ready_ = false;
        destination_ = sockaddr_in{};
    }

    bool send(std::span<const std::byte> packet) {
        if (socket_ == invalid_socket || !destination_ready_) {
            return false;
        }
        const int sent = ::sendto(
            socket_,
            reinterpret_cast<const char*>(packet.data()),
            static_cast<int>(packet.size()),
            0,
            reinterpret_cast<const sockaddr*>(&destination_),
            static_cast<int>(sizeof(sockaddr_in)));
        return sent == static_cast<int>(packet.size());
    }

    bool is_open() const noexcept {
        return socket_ != invalid_socket;
    }

private:
    bool started_ = false;
    SocketHandle socket_ = invalid_socket;
    sockaddr_in destination_{};
    bool destination_ready_ = false;
};

UdpSender::UdpSender() : implementation_(new Implementation()) {}

UdpSender::~UdpSender() {
    delete implementation_;
}

bool UdpSender::open(const std::string& address, std::uint16_t port) {
    return implementation_->open(address, port);
}

void UdpSender::close() {
    implementation_->close();
}

bool UdpSender::send(std::span<const std::byte> packet) {
    return implementation_->send(packet);
}

bool UdpSender::is_open() const noexcept {
    return implementation_->is_open();
}

} // namespace x32bridge
