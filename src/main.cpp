#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <random>
#include <cstdint>
#include <winsock2.h>
#pragma comment(lib, "iphlpapi.lib")
#pragma comment(lib, "ws2_32.lib")

// =========================
// TCP CLIENT WRAPPER
// =========================
class TcpClient
{
private:
    SOCKET socketHandle;
    bool connected = false;

public:
    bool isConnected() const { return connected; }

    bool connectTo(const std::string& ip, int port)
    {
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
        {
            std::cout << "WSAStartup failed" << std::endl;
            return false;
        }

        socketHandle = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (socketHandle == INVALID_SOCKET)
        {
            std::cout << "Socket creation failed" << std::endl;
            WSACleanup();
            return false;
        }

        sockaddr_in serverAddress;
        serverAddress.sin_family = AF_INET;
        serverAddress.sin_port = htons(port);
        serverAddress.sin_addr.s_addr = inet_addr(ip.c_str());

        if (connect(socketHandle, (sockaddr*)&serverAddress, sizeof(serverAddress)) == SOCKET_ERROR)
        {
            std::cout << "Connection failed" << std::endl;
            closesocket(socketHandle);
            WSACleanup();
            return false;
        }

        connected = true;
        std::cout << "[LOG] Connected to server " << ip << ":" << port << std::endl;
        return true;
    }

    bool sendData(const uint8_t* data, size_t size)
    {
        if (!connected) return false;

        int result = send(socketHandle, (const char*)data, size, 0);
        return result == size;
    }

    bool receiveData(std::vector<uint8_t>& buffer)
    {
        if (!connected) return false;

        uint8_t temp[1024];
        int bytes = recv(socketHandle, (char*)temp, sizeof(temp), 0);

        if (bytes <= 0) return false;

        buffer.assign(temp, temp + bytes);
        return true;
    }

    void closeConnection()
    {
        if (connected)
        {
            closesocket(socketHandle);
            WSACleanup();
            connected = false;
            std::cout << "[LOG] Disconnected from server" << std::endl;
        }
    }

    ~TcpClient()
    {
        closeConnection();
    }
};

// =========================
// STM32 PACKET EMULATOR
// =========================
struct Packet
{
    uint8_t start;
    uint8_t address;
    uint8_t type;
    uint8_t high;
    uint8_t low;
    uint8_t crc;
};

uint8_t calculateCRC(const Packet& packet)
{
    return packet.address ^ packet.type ^ packet.high ^ packet.low;
}

Packet createPacket(uint8_t address, uint16_t value, uint8_t type = 0x01)
{
    Packet packet;

    packet.start = 0xAA;
    packet.address = address;
    packet.type = type;

    packet.high = (value >> 8) & 0xFF;
    packet.low = value & 0xFF;

    packet.crc = calculateCRC(packet);

    return packet;
}

void sendPacket(TcpClient& client, const Packet& packet)
{
    client.sendData(reinterpret_cast<const uint8_t*>(&packet), sizeof(Packet));
}

void printPacket(const Packet& packet)
{
    std::cout
        << "TX -> "
        << std::hex
        << (int)packet.start << " "
        << (int)packet.address << " "
        << (int)packet.type << " "
        << (int)packet.high << " "
        << (int)packet.low << " "
        << (int)packet.crc
        << std::dec
        << std::endl;
}

// =========================
// MAIN
// =========================
int main()
{
    TcpClient client;

    if (!client.connectTo("127.0.0.1", 9000))
        return 1;

    // Start receiver thread
    std::thread receiverThread([&client]() {
        std::vector<uint8_t> buffer;
        while (client.isConnected()) {
            if (client.receiveData(buffer)) {
                std::cout << "RX -> ";
                for (uint8_t b : buffer) {
                    std::cout << std::hex << (int)b << " ";
                }
                std::cout << std::dec << std::endl;
            } else {
                std::cout << "[LOG] Connection closed by server or error occurred." << std::endl;
                client.closeConnection();
                break;
            }
        }
    });

    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<> temperatureDist(20, 80);
    std::uniform_int_distribution<> pressureDist(900, 1300);
    std::uniform_int_distribution<> speedDist(0, 3000);

    while (client.isConnected())
    {
        uint16_t temperature = temperatureDist(gen);
        uint16_t pressure = pressureDist(gen);
        uint16_t speed = speedDist(gen);

        Packet p1 = createPacket(0x01, temperature);
        Packet p2 = createPacket(0x02, pressure);
        Packet p3 = createPacket(0x03, speed);

        printPacket(p1);
        sendPacket(client, p1);

        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        printPacket(p2);
        sendPacket(client, p2);

        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        printPacket(p3);
        sendPacket(client, p3);

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    client.closeConnection();
    if (receiverThread.joinable()) {
        receiverThread.join();
    }
    return 0;
}
