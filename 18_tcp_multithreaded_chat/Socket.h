#ifndef CN_PRACTICAL_SOCKET_H
#define CN_PRACTICAL_SOCKET_H

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
using SocketHandle = SOCKET;
using AddressLength = int;
constexpr SocketHandle INVALID_HANDLE = INVALID_SOCKET;
#else
#include <arpa/inet.h>
#include <cerrno>
#include <csignal>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
using SocketHandle = int;
using AddressLength = socklen_t;
constexpr SocketHandle INVALID_HANDLE = -1;
#endif

#include <algorithm>
#include <codecvt>
#include <cstdint>
#include <istream>
#include <locale>
#include <stdexcept>
#include <string>

inline void startSockets() {
#ifdef _WIN32
    struct Winsock {
        Winsock() {
            WSADATA data{};
            if (WSAStartup(MAKEWORD(2, 2), &data) != 0) {
                throw std::runtime_error("WSAStartup failed");
            }
        }
        ~Winsock() { WSACleanup(); }
    };
    static Winsock winsock;
#else
    // A send to a closed TCP peer should report an error, like Java's write().
    std::signal(SIGPIPE, SIG_IGN);
#endif
}

inline int socketError() {
#ifdef _WIN32
    return WSAGetLastError();
#else
    return errno;
#endif
}

inline std::runtime_error socketFailure(const char* operation) {
    return std::runtime_error(std::string(operation) + " failed (socket error "
                              + std::to_string(socketError()) + ")");
}

// Owns one socket, so it also closes if an operation throws.
class Socket {
public:
    explicit Socket(SocketHandle handle) : handle(handle) {
        if (handle == INVALID_HANDLE) throw socketFailure("socket or accept");
    }

    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;

    Socket(Socket&& other) noexcept : handle(other.handle) {
        other.handle = INVALID_HANDLE;
    }

    ~Socket() {
        if (handle == INVALID_HANDLE) return;
#ifdef _WIN32
        closesocket(handle);
#else
        close(handle);
#endif
    }

    SocketHandle get() const { return handle; }

private:
    SocketHandle handle;
};

inline Socket openSocket(int type) {
    startSockets();
    return Socket(socket(AF_INET, type, 0));
}

inline sockaddr_in ipv4Address(const char* ip, int port) {
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    if (inet_pton(AF_INET, ip, &address.sin_addr) != 1) {
        throw std::runtime_error("Invalid IPv4 address: " + std::string(ip));
    }
    return address;
}

inline void bindSocket(const Socket& s, int port) {
    sockaddr_in address = ipv4Address("0.0.0.0", port);
    if (bind(s.get(), reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0) {
        throw socketFailure("bind");
    }
}

inline Socket listenTcp(int port) {
    Socket s = openSocket(SOCK_STREAM);
#ifndef _WIN32
    int reuse = 1;
    if (setsockopt(s.get(), SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) != 0) {
        throw socketFailure("setsockopt");
    }
#endif
    bindSocket(s, port);
    if (listen(s.get(), 50) != 0) throw socketFailure("listen");
    return s;
}

inline Socket acceptTcp(const Socket& listener, sockaddr_in* peer = nullptr) {
    AddressLength length = sizeof(sockaddr_in);
    return Socket(accept(listener.get(), reinterpret_cast<sockaddr*>(peer),
                         peer ? &length : nullptr));
}

inline Socket connectTcp(const char* ip, int port) {
    Socket s = openSocket(SOCK_STREAM);
    sockaddr_in address = ipv4Address(ip, port);
    if (connect(s.get(), reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0) {
        throw socketFailure("connect");
    }
    return s;
}

inline std::string ipAddress(const sockaddr_in& peer) {
    char text[INET_ADDRSTRLEN]{};
    if (!inet_ntop(AF_INET, &peer.sin_addr, text, sizeof(text))) {
        throw socketFailure("inet_ntop");
    }
    return text;
}

class SocketTimeout : public std::runtime_error {
public:
    SocketTimeout() : std::runtime_error("Socket receive timed out") {}
};

inline void setReceiveTimeout(const Socket& s, int milliseconds) {
#ifdef _WIN32
    DWORD timeout = milliseconds;
#else
    timeval timeout{milliseconds / 1000, (milliseconds % 1000) * 1000};
#endif
    if (setsockopt(s.get(), SOL_SOCKET, SO_RCVTIMEO,
                   reinterpret_cast<const char*>(&timeout), sizeof(timeout)) != 0) {
        throw socketFailure("setsockopt");
    }
}

// TCP is a byte stream. One send/recv call can transfer fewer bytes than requested.
inline void sendAll(const Socket& s, const char* data, int size) {
    while (size > 0) {
        int n = send(s.get(), data, size, 0);
        if (n <= 0) throw socketFailure("send");
        data += n;
        size -= n;
    }
}

inline void readExact(const Socket& s, char* data, int size) {
    while (size > 0) {
        int n = recv(s.get(), data, size, 0);
        if (n == 0) throw std::runtime_error("Peer closed the TCP connection");
        if (n < 0) {
            int error = socketError();
#ifdef _WIN32
            if (error == WSAETIMEDOUT || error == WSAEWOULDBLOCK) throw SocketTimeout();
#else
            if (error == EAGAIN || error == EWOULDBLOCK) throw SocketTimeout();
#endif
            throw socketFailure("recv");
        }
        data += n;
        size -= n;
    }
}

inline std::u16string toUtf16(const std::string& text) {
    std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> converter;
    return converter.from_bytes(text);
}

inline std::string toUtf8(const std::u16string& text) {
    std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> converter;
    return converter.to_bytes(text);
}

// Match Scanner.nextLine() for LF and CRLF input on either platform.
inline bool readLine(std::istream& input, std::string& line) {
    if (!std::getline(input, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return true;
}

// Java writeUTF sends a 2-byte big-endian length and modified UTF-8.
// Encode UTF-16 units individually, including NUL and each half of a surrogate pair.
inline void writeUTF(const Socket& s, const std::string& text) {
    std::string packet(2, '\0');
    for (char16_t ch : toUtf16(text)) {
        if (ch >= 1 && ch <= 0x7f) {
            packet += static_cast<char>(ch);
        } else if (ch <= 0x7ff) {
            packet += static_cast<char>(0xc0 | (ch >> 6));
            packet += static_cast<char>(0x80 | (ch & 0x3f));
        } else {
            packet += static_cast<char>(0xe0 | (ch >> 12));
            packet += static_cast<char>(0x80 | ((ch >> 6) & 0x3f));
            packet += static_cast<char>(0x80 | (ch & 0x3f));
        }
    }
    std::size_t length = packet.size() - 2;
    if (length > 65535) throw std::runtime_error("writeUTF text exceeds 65535 encoded bytes");
    packet[0] = static_cast<char>(length >> 8);
    packet[1] = static_cast<char>(length & 0xff);
    sendAll(s, packet.data(), static_cast<int>(packet.size()));
}

inline std::string readUTF(const Socket& s) {
    unsigned char header[2];
    readExact(s, reinterpret_cast<char*>(header), 2);
    std::string packet((header[0] << 8) | header[1], '\0');
    readExact(s, packet.data(), static_cast<int>(packet.size()));

    std::u16string text;
    std::size_t i = 0;
    auto continuation = [&]() {
        if (i < packet.size()) {
            unsigned char ch = packet[i++];
            if ((ch & 0xc0) == 0x80) return ch & 0x3f;
        }
        throw std::runtime_error("Invalid modified UTF-8");
    };
    while (i < packet.size()) {
        unsigned char ch = packet[i++];
        if (ch < 0x80) {
            text += ch;
        } else if ((ch & 0xe0) == 0xc0) {
            text += (ch & 0x1f) * 64 + continuation();
        } else if ((ch & 0xf0) == 0xe0) {
            int second = continuation();
            text += (ch & 0x0f) * 4096 + second * 64 + continuation();
        } else {
            throw std::runtime_error("Invalid modified UTF-8");
        }
    }
    return toUtf8(text);
}

// Java writeLong/readLong use eight bytes in big-endian order.
inline void writeLong(const Socket& s, std::uint64_t value) {
    char bytes[8];
    for (int i = 7; i >= 0; --i) {
        bytes[i] = static_cast<char>(value & 0xff);
        value >>= 8;
    }
    sendAll(s, bytes, sizeof(bytes));
}

inline std::uint64_t readLong(const Socket& s) {
    unsigned char bytes[8];
    readExact(s, reinterpret_cast<char*>(bytes), sizeof(bytes));
    std::uint64_t value = 0;
    for (unsigned char byte : bytes) value = (value << 8) | byte;
    return value;
}

inline void sendDatagram(const Socket& s, const sockaddr_in& peer, const char* data, int size) {
    if (sendto(s.get(), data, size, 0,
               reinterpret_cast<const sockaddr*>(&peer), sizeof(peer)) != size) {
        throw socketFailure("sendto");
    }
}

inline void sendDatagram(const Socket& s, const sockaddr_in& peer, const std::string& text) {
    sendDatagram(s, peer, text.data(), static_cast<int>(text.size()));
}

inline int receiveDatagram(const Socket& s, char* data, int size, sockaddr_in* peer = nullptr) {
    AddressLength length = sizeof(sockaddr_in);
    int n = recvfrom(s.get(), data, size, 0, reinterpret_cast<sockaddr*>(peer),
                     peer ? &length : nullptr);
#ifdef _WIN32
    // Like Java, keep the first 'size' bytes of a datagram larger than the buffer.
    if (n < 0 && socketError() == WSAEMSGSIZE) return size;
#endif
    if (n < 0) throw socketFailure("recvfrom");
    return n;
}

#endif
