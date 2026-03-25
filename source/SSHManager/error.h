#pragma once
#include <exception>

class ssh_error : public std::exception {
public:
    ssh_error(const char *);
    const char *what() const noexcept override;
protected:
    const char *msg_;
};

class session_error : public ssh_error {
public:
     explicit session_error();
};

class connection_error : public ssh_error {
public:
    explicit connection_error(const char*);
};

class channel_error : public ssh_error {
public:
    explicit channel_error(const char *);
};
