#pragma once
#include <string>
#include <netdb.h>
#include <openssl/ssl.h>
#include <vector>
#include <array>
#include "../Headers/Headers.hpp"

class NetHandler {
public:
    NetHandler(const char *, const char *, struct addrinfo &, Headers);
    ~NetHandler();

    void SetSuccess(bool);
    bool GetSuccess();

    void SetReady(bool);
    bool GetReady();

    std::string GetResponse();
    std::string GetResponseHeader();

    Headers *GetHeaders();

    void ShutDown();
    // Make these two into a single function for ease of use. Maybe
    int Send();
    int Recieve();

        /*
        <= 0
        The write operation was not successful, because either the
        connection was closed, an error occurred or action must be
        taken by the calling process.  Call SSL_get_error() with
        the return value ret to find out the reason.

        Old documentation indicated a difference between 0 and -1,
        and that -1 was retryable.  You should instead call
        SSL_get_error() to find out if it's retryable.
       */
private:
    int CreateSocket(const char *, const char *, struct addrinfo &);
    void CreateSSL();
    void CrashLanding();
    // int BuildRequest();

    // Not sure if setting the values here is something i should
    SSL_CTX *ctx;
    SSL     *ssl;
    int     sockfd;
    bool    is_success;
    bool    is_ready;
    bool    is_closed;

    std::string host;
    std::string port;
    struct addrinfo hints;

    Headers headers;

    std::string header;
    std::string response;
    std::string request;
};
