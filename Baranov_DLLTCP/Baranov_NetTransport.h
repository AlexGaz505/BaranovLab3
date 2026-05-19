#pragma once
#include <boost/asio.hpp>
#include <map>
#include <mutex>
#include <memory>
#include <queue>
#include <condition_variable>
#include "Baranov_ITransport.h"
#include "Baranov_Exports.h"

class BARANOV_API Baranov_ServerTransport : public Baranov_ITransport {
public:
    static boost::asio::io_context serverIo;
    static std::map<int, std::shared_ptr<boost::asio::ip::tcp::socket>> clientTable;
    static std::mutex globalNetMutex;
    static std::condition_variable queueCV;
    static std::queue<Baranov_Message> messageQueue;
    static int idGenerator;

    int currentId;
    Baranov_ServerTransport(int id) : currentId(id) {}

    void send(Baranov_Message& m) override;
    void receive(Baranov_Message& m) override;

    static void ListenProcedure(std::shared_ptr<boost::asio::ip::tcp::socket> sock, int id);
    static Baranov_Message Fetch(boost::asio::ip::tcp::socket& sock);
};

class BARANOV_API Baranov_ClientTransport : public Baranov_ITransport {
public:
    static boost::asio::io_context clientIo;
    static std::shared_ptr<boost::asio::ip::tcp::socket> persistentSocket;

    int currentId;
    Baranov_ClientTransport(int id = 0) : currentId(id) {}

    void send(Baranov_Message& m) override;
    void receive(Baranov_Message& m) override;

    static Baranov_Message Fetch(boost::asio::ip::tcp::socket& sock);
};