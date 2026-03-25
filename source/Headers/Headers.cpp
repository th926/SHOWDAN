/*
 * Note, the use of std::map here might be wrong
 * for some of these reasons:
 * in SetHeader, I believe there is a chance that
 * the map can outlive the char *, if the char * header
 * is malloced.
 *
 * femtanyl
 * ==============
 * P3T
 * PUSH UR TMPR
 *
 * Black Dresses
 * ==============
 * FEEL SOMETHING
 */
#include <cstddef>
#include <map>
#include <format>
#include "Headers.hpp"


Headers::Headers() {}

Headers::~Headers() {}

void Headers::SetHeader(std::string key, std::string value) {
    headers.insert_or_assign(key, value);
}

/*
 * Checks for the requested header
 * if found it returns it.
 * Otherwise returns nullptr
 */
const char * Headers::GetHeader(const char *to_get) {
    if (headers.contains(to_get)) {
        return reinterpret_cast<const char *>(headers[to_get].c_str());
    }
    return nullptr;
}

void Headers::RemoveHeader(const char *key) {
    headers.erase(key);
}

std::string Headers::Build() {
    std::string result;
    result.append(method);
    result.append(" ");
    result.append(endpoint);
    result.append(" ");
    result.append(version);
    result.append("\r\n");

    for (const auto& [key, value] : headers) {
        result.append(std::format("{}: {}\r\n", key, value));
    }
    result.append("\r\n");
    return result;
}

void Headers::SetMethod(const char *in_method) {
    method = in_method;
}

void Headers::SetEndpoint(const char *in_endpoint) {
    endpoint = in_endpoint;
}

void Headers::SetVersion(const char *in_version) {
    version = in_version;
}

const char * Headers::GetMethod() {
    return method.c_str();
}

const char * Headers::GetEndpoint() {
    return endpoint.c_str();
}

const char * Headers::GetVersion() {
    return version.c_str();
}
