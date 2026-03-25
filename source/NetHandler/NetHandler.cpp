#include <cstring>
#include <openssl/ssl.h>
#include <openssl/err.h>

#include <string>
#include <cstdio>
#include <iostream>
#include <unistd.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <vector>

#include "NetHandler.hpp"
#include "../Headers/Headers.hpp"
#include "../wpengine_info.hpp"

#define SEPARATOR "\r\n";
#define COLON ":"

NetHandler::NetHandler(const char *host, const char *port, struct addrinfo &hints, Headers in_headers) :
    sockfd(CreateSocket(host, port, hints)),
    ctx(nullptr),
    ssl(nullptr),
    host(host),
    port(port),
    hints(hints), // TODO make sure the other one does not outlive the argument
    is_success(true),
    is_ready(false),
    is_closed(false),
    headers(in_headers) {
    CreateSSL();
    if (!GetSuccess()) {
        std::cerr << "There was a problem initializing the NetHandler object\n";
        std::cerr << "Check logs or lock in\n";
        exit(1);
    }
}

void NetHandler::CreateSSL() {
    ctx = SSL_CTX_new(TLS_client_method());
    if (ctx == nullptr) {
        ERR_print_errors_fp(stderr);
        SetSuccess(false);
    }

    SSL_CTX_set_verify(ctx, SSL_VERIFY_PEER, NULL);

    if (!SSL_CTX_set_default_verify_paths(ctx)) {
        ERR_print_errors_fp(stderr);
        SetSuccess(false);
    }

    if (!SSL_CTX_set_min_proto_version(ctx, TLS1_2_VERSION)) {
        ERR_print_errors_fp(stderr);
        SetSuccess(false);
    }

    if ((ssl = SSL_new(ctx)) == NULL) {
        ERR_print_errors_fp(stderr);
        SetSuccess(false);
    }

    SSL_set_fd(ssl, sockfd);

    if (!SSL_set_tlsext_host_name(ssl, HOST)) {
        ERR_print_errors_fp(stderr);
        SetSuccess(false);
    }

    /*
    * Ensure we check during certificate verification that the server has
    * supplied a certificate for the hostname that we were expecting.
    */
    if (!SSL_set1_host(ssl, HOST)) {
        ERR_print_errors_fp(stderr);
        SetSuccess(false);
    }

    if (SSL_connect(ssl) < 1) {
        fprintf(stderr, "Failed SSL_connecting to server\n");

        if(SSL_get_verify_result(ssl) != X509_V_OK) {
            fprintf(stderr, "Verify error: %s", X509_verify_cert_error_string(SSL_get_verify_result(ssl)));
            ERR_print_errors_fp(stderr);
        }
        SetSuccess(false);
    }
}

int NetHandler::CreateSocket(const char *server, const char *port, struct addrinfo &hints) {
    std::cout << "connecting to " << server << ":" << port << "\n";
    struct addrinfo *res    {nullptr};
    struct addrinfo *p      {nullptr};
    int status  {0};
    int socktmp {0};

    if ((status = getaddrinfo(server, port, &hints, &res)) != 0) {
        std::cerr << gai_strerror(status);
        return -1;
    }

    if (res == nullptr) {
        std::cerr << "Could not find domain\n";
        return -1;
    }

    for(p = res; p != nullptr; p = p->ai_next) {
        if ((socktmp = socket(p->ai_family, p->ai_socktype, p->ai_protocol)) == -1) {
            perror("Failed creating socket");
            continue;
        }
        if (connect(socktmp, p->ai_addr, p->ai_addrlen) == -1) {
            perror("Failed connecting to socket");
            continue;
        }
        break;
    }

    if (p == nullptr) {
        std::cerr << "Failed in socket loop shit\n";
        return -1;
    }

    freeaddrinfo(res);
    return socktmp;
}

NetHandler::~NetHandler() {
    CrashLanding();
}

void NetHandler::SetSuccess(bool b) {
    is_success = b;
}

bool NetHandler::GetSuccess() {
    return is_success;
}

void NetHandler::SetReady(bool b) {
    is_ready = b;
}

bool NetHandler::GetReady() {
    return is_ready;
}

void NetHandler::CrashLanding() {
    if (ssl) {
        SSL_free(ssl);
    }
    if (ctx) {
        SSL_CTX_free(ctx);
    }
    if (sockfd) {
        close(sockfd);
        sockfd = 0;
    }
    is_closed = true;
}

std::string NetHandler::GetResponse() {
    return response;
}

std::string NetHandler::GetResponseHeader() {
    return header;
}

Headers *NetHandler::GetHeaders() {
    return &headers;
}

void NetHandler::ShutDown() {
    CrashLanding();
}

// No way this cannot be made better
// int NetHandler::BuildRequest() {
//     if (headers.empty()) {
//         std::cerr << "Set the headers before sending or building requests\n";
//         return -1;
//     }
//     // Hacking hard here assuming that the first three is version method and path
//     for (int i = 0; i < 3; i++) {
//         std::string tmp {headers[i].GetVal()};
//         if (i < 3) {
//             tmp.append(" ");
//         }
//         request.append(tmp);
//     }
//     request.append("\r\n");
//     for (int i = 0; i < headers.size(); i++) {
//         std::string tmp {headers[i].GetKey()};
//         tmp.append(": ");
//         tmp.append(headers[i].GetVal());
//         tmp.append("\r\n");
//         request.append(tmp);
//     }
//     request.append("\r\n");
//     return 0;
// }

// TODO make sure this works
// Search: "testing networking code"
// This needs more work, most cpp function calls are probably incomplete
int NetHandler::Send() {
    response.clear();
    header.clear();
    if (is_closed) {
        CrashLanding();
        sockfd = CreateSocket(host.c_str(), port.c_str(), hints);
        CreateSSL();
    }
    if (strncmp(headers.GetHeader("Connection"), "close", sizeof("close")) == 0) {
        is_closed = true;
    }
    char buffer[1024];
    char tmp_buffer[1024];
    size_t readbytes = 0;
    int buffer_header_end_index = 0;
    int byteswritten = 0;

    constexpr const int http_end_size = 4;
    constexpr const char *http_end = "\r\n\r\n";

    // TODO double check this shit next week lol
    Headers *headerlist = GetHeaders();
    request = headerlist->Build();

    std::cout << "Request sendt: \n" << request;
    byteswritten = SSL_write(ssl, request.c_str(), request.length());
    if (byteswritten != request.length()) {
        std::cerr << "did not write successfully\n";
        return -1;
    }

    while(SSL_read_ex(ssl, buffer, sizeof(buffer), &readbytes)) {
        for (int i = 0; i < readbytes - http_end_size; i++) {
            if (strncmp((buffer + i), http_end, http_end_size) == 0) {
                buffer_header_end_index = i;
                header.append(buffer, buffer_header_end_index + http_end_size);
                goto header_found;
            }
        }
        header.append(buffer, readbytes);
    }
    header_found:
    if (readbytes == 0) { // Handle the case where the connection is closed
        if (SSL_get_error(ssl, readbytes) == SSL_ERROR_ZERO_RETURN) {

        }
        is_closed = true;
        return -1;
    }
    int leftover_size = (readbytes - buffer_header_end_index);
    memcpy(tmp_buffer, (buffer + buffer_header_end_index), leftover_size);
    response.append(tmp_buffer, leftover_size);

    while(SSL_read_ex(ssl, buffer, sizeof(buffer), &readbytes)) {
        response.append(buffer, readbytes);
    }

    std::cout << header << "\n" << response << "\n";
    return 0;
}
