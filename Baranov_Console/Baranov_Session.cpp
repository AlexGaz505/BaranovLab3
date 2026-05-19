#include "Baranov_Session.h"

Baranov_Session::Baranov_Session(int id) : sessionId(id) {}

void Baranov_Session::addMessage(const Baranov_Message& m) {
    std::lock_guard<std::mutex> lock(mtx);
    messages.push(m);
    cv.notify_one();
}

bool Baranov_Session::getMessage(Baranov_Message& m) {
    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [this]() { return !messages.empty(); });

    m = messages.front();
    messages.pop();

    return true;
}