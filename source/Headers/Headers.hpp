#pragma once
#include <map>

class Headers {
public:
    Headers();
    ~Headers();
    void SetHeader(std::string, std::string);
    const char * GetHeader(const char *);
    void RemoveHeader(const char *);
    std::string Build();
    void SetMethod(const char *);
    void SetEndpoint(const char *);
    void SetVersion(const char *);
    const char * GetMethod();
    const char * GetEndpoint();
    const char * GetVersion();
    // void SetHeaders();
    // void GetHeaders();
private:
    std::map<std::string, std::string> headers;
    std::string method;
    std::string endpoint; // is a string because when
    std::string version;
};
