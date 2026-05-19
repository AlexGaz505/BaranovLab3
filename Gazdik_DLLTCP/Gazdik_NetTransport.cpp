#define BARANOV_DLL_EXPORTS
#include "pch.h"
#include "Baranov_NetTransport.h"
#include <thread>

boost::asio::io_context Baranov_ServerTransport::serverIo;
std::map<int, std::shared_ptr<boost::asio::ip::tcp::socket>> Baranov_ServerTransport::clientTable;
std::mutex Baranov_ServerTransport::globalNetMutex;
std::condition_variable Baranov_ServerTransport::queueCV;
std::queue<Baranov_Message> Baranov_ServerTransport::messageQueue;
int Baranov_ServerTransport::idGenerator = 2000;

void Baranov_ServerTransport::send(Baranov_Message& m) {
    try {
        std::shared_ptr<boost::asio::ip::tcp::socket> targetSocket = nullptr;
        {
            std::scoped_lock lock(globalNetMutex);
            if (clientTable.find(m.header.receiverId) != clientTable.end()) {
                targetSocket = clientTable[m.header.receiverId];
            }
        }

        if (targetSocket && targetSocket->is_open()) {
            boost::asio::write(*targetSocket, boost::asio::buffer(&m.header, sizeof(Baranov_Header)));
            if (m.header.payloadBytes > 0) {
                boost::asio::write(*targetSocket, boost::asio::buffer(m.textPayload.data(), m.header.payloadBytes));
            }
        }
    }
    catch (...) {}
}

void Baranov_ServerTransport::receive(Baranov_Message& m) {
    std::unique_lock<std::mutex> lock(globalNetMutex);
    queueCV.wait(lock, [] { return !messageQueue.empty(); });

    m = messageQueue.front();
    messageQueue.pop();
}

void Baranov_ServerTransport::ListenProcedure(std::shared_ptr<boost::asio::ip::tcp::socket> sock, int id) {
    try {
        while (sock->is_open()) {
            Baranov_Message m = Fetch(*sock);
            m.header.senderId = id;

            {
                std::scoped_lock lock(globalNetMutex);
                messageQueue.push(m);
            }
            queueCV.notify_one();
        }
    }
    catch (...) {}

    std::scoped_lock lock(globalNetMutex);
    clientTable.erase(id);
}

Baranov_Message Baranov_ServerTransport::Fetch(boost::asio::ip::tcp::socket& sock) {
    Baranov_Header h;
    boost::asio::read(sock, boost::asio::buffer(&h, sizeof(h)));
    std::wstring txt = L"";
    if (h.payloadBytes > 0) {
        txt.resize(h.payloadBytes / sizeof(wchar_t));
        boost::asio::read(sock, boost::asio::buffer(&txt[0], h.payloadBytes));
    }
    Baranov_Message m;
    m.header = h;
    m.textPayload = txt;
    return m;
}

boost::asio::io_context Baranov_ClientTransport::clientIo;
std::shared_ptr<boost::asio::ip::tcp::socket> Baranov_ClientTransport::persistentSocket;

void Baranov_ClientTransport::send(Baranov_Message& m) {
    try {
        if (persistentSocket && persistentSocket->is_open()) {
            boost::asio::write(*persistentSocket, boost::asio::buffer(&m.header, sizeof(Baranov_Header)));
            if (m.header.payloadBytes > 0) {
                boost::asio::write(*persistentSocket, boost::asio::buffer(m.textPayload.data(), m.header.payloadBytes));
            }
        }
    }
    catch (...) {}
}

void Baranov_ClientTransport::receive(Baranov_Message& m) {
}

Baranov_Message Baranov_ClientTransport::Fetch(boost::asio::ip::tcp::socket& sock) {
    Baranov_Header h;
    boost::asio::read(sock, boost::asio::buffer(&h, sizeof(h)));
    std::wstring txt = L"";
    if (h.payloadBytes > 0) {
        txt.resize(h.payloadBytes / sizeof(wchar_t));
        boost::asio::read(sock, boost::asio::buffer(&txt[0], h.payloadBytes));
    }
    Baranov_Message m;
    m.header = h;
    m.textPayload = txt;
    return m;
}