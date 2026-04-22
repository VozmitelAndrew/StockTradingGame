#pragma once

#include <memory>
#if defined(__MINGW32__) || defined(__MINGW64__)
#undef CPPHTTPLIB_USE_NON_BLOCKING_GETADDRINFO
#endif
#include <httplib.h>

class ServerLoop {
public:
    void Run(int port = 8080);
    void Stop();
private:
    std::unique_ptr<httplib::Server> server;
};
