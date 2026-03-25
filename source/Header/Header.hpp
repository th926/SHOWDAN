#pragma once
#include <string>

class Header {
public:
    Header(const char *, const char *);
    std::string GetVal();
    std::string GetKey();
private:
    std::string key;
    std::string value;
};
