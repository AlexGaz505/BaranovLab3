#include "Baranov_ThreadManager.h"
#include "Baranov_LocalTransport.h"
#include <fstream>
#include <iostream>
#include <filesystem>
#include <windows.h>

std::map<int, std::shared_ptr<Baranov_Session>> Baranov_ThreadManager::sessions;
std::vector<std::thread> Baranov_ThreadManager::workers;
int Baranov_ThreadManager::lastId = -1;

void Baranov_ThreadManager::createWorker(int id) {
    auto session = std::make_shared<Baranov_Session>(id);
    sessions[id] = session;
    lastId = id;
    workers.emplace_back(std::thread(workerLogic, id));
    std::wcout << L"Поток [" << id << L"] инициализирован" << std::endl;
}

bool Baranov_ThreadManager::terminateLast() {
    if (lastId >= 0 && sessions.find(lastId) != sessions.end()) {
        int idBeingRemoved = lastId;

        Baranov_Message msg;
        msg.header.receiverId = lastId;
        msg.header.command = 1;

        Baranov_LocalTransport local(-1);
        msg.send(&local);

        if (workers.back().joinable()) {
            workers.back().join();
        }
        workers.pop_back();

        std::wcout << L"Поток [" << idBeingRemoved << L"] успешно завершен" << std::endl;

        sessions.erase(lastId);
        lastId--;
        return true;
    }
    return false;
}

std::shared_ptr<Baranov_Session> Baranov_ThreadManager::getSession(int id) {
    if (sessions.find(id) != sessions.end()) return sessions[id];
    return nullptr;
}

std::map<int, std::shared_ptr<Baranov_Session>>& Baranov_ThreadManager::getAllSessions() {
    return sessions;
}

void Baranov_ThreadManager::workerLogic(int id) {
    wchar_t exePath[MAX_PATH];
    GetModuleFileNameW(NULL, exePath, MAX_PATH);
    std::filesystem::path rootDir = std::filesystem::path(exePath).parent_path();
    std::filesystem::path sessionDir = rootDir / L"Sessions";

    if (!std::filesystem::exists(sessionDir)) {
        std::filesystem::create_directories(sessionDir);
    }

    bool isWorking = true;
    Baranov_Message msg;
    Baranov_LocalTransport local(id);

    while (isWorking) {
        msg.receive(&local);

        if (msg.header.command == 1 || msg.header.command == 4) {
            isWorking = false;
        }
        else if (msg.header.command == 3) {
            std::filesystem::path filePath = sessionDir / (std::to_wstring(id) + L".txt");
            std::wofstream outFile(filePath, std::ios::app);

            if (outFile.is_open()) {
                outFile.imbue(std::locale(".UTF8"));
                outFile << msg.textPayload << std::endl;
                outFile.close();
            }
        }
    }
}