#pragma once
#include <string>
#include <cstdint>

enum Baranov_Cmd {
    CMD_START = 0,
    CMD_STOP = 1,
    CMD_UPDATE = 2,
    CMD_DATA = 3,
    CMD_CLOSE = 4
};

struct Baranov_Header {
    int32_t receiverId;
    int32_t senderId;
    int32_t command;
    int32_t payloadBytes;
};

class Baranov_ITransport;

class Baranov_Message {
public:
    Baranov_Header header = { 0 };
    std::wstring textPayload;

    Baranov_Message() = default;

    Baranov_Message(int target, int source, int cmd, const std::wstring& text = L"") {
        header.receiverId = target;
        header.senderId = source;
        header.command = cmd;
        header.payloadBytes = static_cast<int32_t>(text.length() * sizeof(wchar_t));
        textPayload = text;
    }

    void send(Baranov_ITransport* transport);
    void receive(Baranov_ITransport* transport);
};