#include <string>
#include "Header.hpp"
// LAUGHINGFISH
// Forever in your Heart
// Vylet Pony
Header::Header(const char *some, const char *thing) :
    key(some),
    value(thing) {}
std::string Header::GetVal() { return value; }
std::string Header::GetKey() { return key; }
