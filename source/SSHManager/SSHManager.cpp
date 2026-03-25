#include "SSHManager.h"
#include "error.h"
#include <array>
#include <string.h>
#include <iostream>
#include <exception>

SSHManager::SSHManager(const std::string &host, const std::string &environment, const std::string &command)
    : session(create_session()), host(host.c_str()), environment(environment.c_str()), command(command.c_str()) {
    ssh_options_set(session, SSH_OPTIONS_HOST, host.c_str());
    ssh_options_set(session, SSH_OPTIONS_USER, environment.c_str());
    try { create_connection(); } catch (std::exception const &e) { throw e; };
}

SSHManager::~SSHManager () {
    panic();
}

ssh_session SSHManager::get_session() {
    return session;
}

void SSHManager::panic() {
    if (ssh_is_connected(session)) {
        ssh_disconnect(session);
    }
    if (session != nullptr) {
        ssh_free(session);
    }
}

ssh_session SSHManager::create_session() {
    ssh_session tmp_sesh{ nullptr };
    if ((tmp_sesh = ssh_new()) == nullptr) {
        throw session_error();
    }
    return tmp_sesh;
}

void SSHManager::create_connection() {
    if (ssh_connect(session) != SSH_OK) {
        throw connection_error(ssh_get_error(session));
    }
}

ssh_channel SSHManager::create_channel() {
    ssh_channel tmp_channel{ nullptr };
    if (session == nullptr) {
        exit(999);
    }
    if (!ssh_is_connected(session)) {
        std::cerr << "not connected for some reason\n";
        exit(123);
    }
    if((tmp_channel = ssh_channel_new(session)) == nullptr) {
        fprintf(stderr,"%d %s\n",ssh_get_error_code(session),ssh_get_error(session));
        throw connection_error("Failed creating channel from session");
    }
    return tmp_channel;
}

void SSHManager::retrieve_plugin_info(std::string &result) {
    ssh_channel channel = nullptr;
    try {
        channel = create_channel();
    } catch(connection_error const &e) {
        throw e;
    }
    int nbytes;
    std::array<char, 1024> buffer;

    int rc = ssh_channel_open_session(channel);
    if (rc != SSH_OK)
    {
        ssh_channel_free(channel);
        throw channel_error("Failed to establish the remote conenction... I think");
    }

    rc = ssh_channel_request_exec(channel, command);
    if (rc != SSH_OK)
    {
        ssh_channel_close(channel);
        ssh_channel_free(channel);
        throw channel_error("could not execute the request");
    }

    while (true)
    {
        nbytes = ssh_channel_read(channel, buffer.data(), buffer.size(), 0);
        if (nbytes == SSH_ERROR) break;
        if (nbytes == 0) break;
        result.append(buffer.data(), nbytes);
    }

    if (nbytes < 0)
    {
        ssh_channel_close(channel);
        ssh_channel_free(channel);
        throw channel_error("Yes i am going to make propper error handling with these classes");
    }

    ssh_channel_send_eof(channel);
    ssh_channel_close(channel);
    ssh_channel_free(channel);
}

void SSHManager::verify_knownhost(const char *current_environment) {
    enum ssh_known_hosts_e state;
    unsigned char *hash = NULL;
    ssh_key srv_pubkey = NULL;
    size_t hlen;
    char *hexa;
    char *p;
    int cmp;
    int rc;

    rc = ssh_get_server_publickey(session, &srv_pubkey);
    if (rc != SSH_OK) {
        std::cerr << ssh_get_error(session) << "\n";
        throw;
    }

    rc = ssh_get_publickey_hash(srv_pubkey,
                                SSH_PUBLICKEY_HASH_SHA1,
                                &hash,
                                &hlen);
    ssh_key_free(srv_pubkey);
    if (rc != SSH_OK) {
        std::cerr << ssh_get_error(session) << "\n";
        throw;
    }

    state = ssh_session_is_known_server(session);
    switch (state) {
    case SSH_KNOWN_HOSTS_OK:
        /* OK */

        break;
    case SSH_KNOWN_HOSTS_CHANGED:
        // std::cerr << "Host key for server changed: it is now:\n";
        // ssh_print_hash(SSH_PUBLICKEY_HASH_SHA256, hash, hlen);
        // std::cerr << "For security reasons, connection will be stopped\n";
        ssh_clean_pubkey_hash(&hash);
        throw;
    case SSH_KNOWN_HOSTS_OTHER:
        // std::cerr << "The host key for this server was not found but an other
        // type of key exists.\n"; ssh_clean_pubkey_hash(&hash);
        ssh_clean_pubkey_hash(&hash);
        throw;
    case SSH_KNOWN_HOSTS_NOT_FOUND:
        // std::cerr << "Could not find known host file.\n";

        /* FALL THROUGH to SSH_SERVER_NOT_KNOWN behavior */
    case SSH_KNOWN_HOSTS_UNKNOWN:
        if (strncmp(environment, current_environment, strlen(environment)) == 0) {
            if (ssh_session_update_known_hosts(session) > 0) {
                throw; //TODO important to make this special because this is non fatal
            };
            break;
        }
        throw;
    case SSH_KNOWN_HOSTS_ERROR:
        ssh_clean_pubkey_hash(&hash);
        throw;
    }

    ssh_clean_pubkey_hash(&hash);
}

void SSHManager::authenticate() {
    int rc;
    if((rc = ssh_userauth_publickey_auto(session, NULL /* user */, NULL /* passphrase */)) != SSH_OK) {
        throw;
    }
}
