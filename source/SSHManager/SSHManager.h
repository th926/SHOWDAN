#pragma once
#include <libssh/libssh.h>
#include <string>

class SSHManager {
public:
    SSHManager(const char*, const char*, const char*);
    SSHManager(const std::string&, const std::string&, const std::string&);
    ~SSHManager();
    void retrieve_plugin_info(std::string&);
    void verify_knownhost(const char *);
    ssh_session create_session();
    void create_connection();
    ssh_channel create_channel();
    ssh_session get_session();
    void authenticate();
private:
    ssh_session session;
    void panic();
    const char *host;
    const char *environment;
    const char *command;
    std::string pubkey;
    std::string privkey;
};
