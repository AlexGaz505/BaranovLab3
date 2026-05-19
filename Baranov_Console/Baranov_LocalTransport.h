#pragma once
#include "../Baranov_DLLTCP/Baranov_ITransport.h"
#include "Baranov_ThreadManager.h"

class Baranov_LocalTransport : public Baranov_ITransport {
private:
    int id;
public:
    Baranov_LocalTransport(int threadId) : id(threadId) {}

    void send(Baranov_Message& m) override {
        if (m.header.receiverId == -1) {
            for (auto& pair : Baranov_ThreadManager::getAllSessions()) {
                pair.second->addMessage(m);
            }
        }
        else if (m.header.receiverId >= 0) {
            auto session = Baranov_ThreadManager::getSession(m.header.receiverId);
            if (session) {
                session->addMessage(m);
            }
        }
    }

    void receive(Baranov_Message& m) override {
        if (id >= 0) {
            auto session = Baranov_ThreadManager::getSession(id);
            if (session) {
                session->getMessage(m);
            }
        }
    }
};