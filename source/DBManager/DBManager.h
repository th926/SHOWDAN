#pragma once
#include <cstddef>
#include <pqxx/pqxx>

class DBManager {
public:
    DBManager();
    DBManager(const char *);
    ~DBManager();
    void close();
    void set_connection_string(const char *);
    const char * get_connection_string();
    void get_connection_string(std::string&);
    void get_connnection_string(char *, size_t);
    void get_uuid_if_not_set( pqxx::params, std::string&);
    void store_plugin(pqxx::params);
private:
    pqxx::connection db_conn;
    std::string connection_string;
};
