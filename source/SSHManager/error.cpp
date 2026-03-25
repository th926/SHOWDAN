#include "error.h"

ssh_error::ssh_error(const char *msg): msg_(msg) {}
const char *ssh_error::what() const noexcept {
    return msg_;
}

session_error::session_error(): ssh_error("Unable to create session") {}

connection_error::connection_error(const char *error): ssh_error(error) {}

channel_error::channel_error(const char *error) : ssh_error(error) {}
