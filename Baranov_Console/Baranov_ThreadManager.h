#pragma once
#include <thread>
#include <vector>
#include <map>
#include <memory>
#include "Baranov_Session.h"

class Baranov_ThreadManager {
public:
    static void createWorker(int id);
    static bool terminateLast();

    static std::shared_ptr<Baranov_Session> getSession(int id);
    static std::map<int, std::shared_ptr<Baranov_Session>>& getAllSessions();

private:
    static std::map<int, std::shared_ptr<Baranov_Session>> sessions;
    static std::vector<std::thread> workers;
    static int lastId;

    static void workerLogic(int id);
};