#include <iostream>
#include <thread>
#include "Baranov_ThreadManager.h"
#include "Baranov_LocalTransport.h"
#include "../Baranov_DLLTCP/Baranov_Exports.h"
#include "../Baranov_DLLTCP/Baranov_NetTransport.h"

int main() {
    setlocale(LC_ALL, "Russian");
    if (!InitServerNode()) return 1;

    std::wcout << L"Сервер запущен и ожидает подключений..." << std::endl;

    int activeSessions = 0;
    Baranov_ServerTransport networkBus(-2);
    Baranov_LocalTransport localBus(-1);

    while (true) {
        Baranov_Message incoming;
        networkBus.receive(incoming);

        if (incoming.header.receiverId == -2) {
            if (incoming.header.command == 0) {
                Baranov_ThreadManager::createWorker(activeSessions++);
            }
            else if (incoming.header.command == 1) {
                if (activeSessions > 0) {
                    Baranov_ThreadManager::terminateLast();
                    activeSessions--;
                }
            }
            else if (incoming.header.command == 3) {
                std::wcout << L"[Главный поток] Сообщение: " << incoming.textPayload << std::endl;
            }

            Baranov_Message response(incoming.header.senderId, -2, 2, std::to_wstring(activeSessions));
            response.send(&networkBus);
        }
        else if (incoming.header.receiverId == -1) {
            incoming.send(&localBus);
            if (incoming.header.command == 3) {
                std::wcout << L"[Главный поток] Сообщение: " << incoming.textPayload << std::endl;
            }
            Baranov_Message response(incoming.header.senderId, -2, 2, std::to_wstring(activeSessions));
            response.send(&networkBus);
        }
        else {
            incoming.send(&localBus);
            Baranov_Message response(incoming.header.senderId, -2, 2, std::to_wstring(activeSessions));
            response.send(&networkBus);
        }
    }
    return 0;
}