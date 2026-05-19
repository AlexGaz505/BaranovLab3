#include "pch.h"
#include "Baranov_Exports.h"
#include "Baranov_NetTransport.h"
#include <thread>

extern "C" {
    __declspec(dllexport) bool InitServerNode() {
        std::thread([]() {
            try {
                boost::asio::ip::tcp::acceptor acc(Baranov_ServerTransport::serverIo,
                    boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), 8080));
                while (true) {
                    auto sock = std::make_shared<boost::asio::ip::tcp::socket>(Baranov_ServerTransport::serverIo);
                    acc.accept(*sock);
                    int newId;
                    {
                        std::scoped_lock lock(Baranov_ServerTransport::globalNetMutex);
                        newId = ++Baranov_ServerTransport::idGenerator;
                        Baranov_ServerTransport::clientTable[newId] = sock;
                    }
                    std::thread(Baranov_ServerTransport::ListenProcedure, sock, newId).detach();
                }
            }
            catch (...) {}
            }).detach();
        return true;
    }

    __declspec(dllexport) void SendNetworkMessage(int target, int command, const wchar_t* text) {
        try {
            if (!Baranov_ClientTransport::persistentSocket || !Baranov_ClientTransport::persistentSocket->is_open()) {
                Baranov_ClientTransport::persistentSocket = std::make_shared<boost::asio::ip::tcp::socket>(Baranov_ClientTransport::clientIo);
                boost::asio::ip::tcp::resolver res(Baranov_ClientTransport::clientIo);
                boost::asio::connect(*Baranov_ClientTransport::persistentSocket, res.resolve("127.0.0.1", "8080"));
            }

            std::wstring payload = text ? text : L"";
            Baranov_Header h = { target, 0, command, static_cast<int32_t>(payload.length() * sizeof(wchar_t)) };

            boost::asio::write(*Baranov_ClientTransport::persistentSocket, boost::asio::buffer(&h, sizeof(h)));
            if (h.payloadBytes > 0) {
                boost::asio::write(*Baranov_ClientTransport::persistentSocket, boost::asio::buffer(payload.data(), h.payloadBytes));
            }
        }
        catch (...) {
            if (Baranov_ClientTransport::persistentSocket) {
                boost::system::error_code ec;
                Baranov_ClientTransport::persistentSocket->close(ec);
            }
        }
    }

    __declspec(dllexport) int ReceiveSyncInfo() {
        try {
            if (!Baranov_ClientTransport::persistentSocket || !Baranov_ClientTransport::persistentSocket->is_open()) return -1;
            Baranov_Message m = Baranov_ClientTransport::Fetch(*Baranov_ClientTransport::persistentSocket);
            return std::stoi(m.textPayload);
        }
        catch (...) {
            if (Baranov_ClientTransport::persistentSocket) {
                boost::system::error_code ec;
                Baranov_ClientTransport::persistentSocket->close(ec);
            }
            return -1;
        }
    }
}