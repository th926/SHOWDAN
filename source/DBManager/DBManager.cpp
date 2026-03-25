#include "DBManager.h"
#include <exception>

DBManager::DBManager(const char *custom_conn_string): connection_string(custom_conn_string), db_conn(custom_conn_string) {}

DBManager::~DBManager() {}

void DBManager::get_uuid_if_not_set(pqxx::params params, std::string &result) {
    constexpr const char * env_query{R"(
        WITH ins AS (
          INSERT INTO environments (name)
          VALUES ($1)
          ON CONFLICT (name) DO NOTHING
          RETURNING id
        )
        SELECT id FROM ins
        UNION
        SELECT id FROM environments WHERE name = $1
        LIMIT 1
    )"};
    pqxx::work worker {db_conn};
    pqxx::result res = worker.exec( env_query, params );
    worker.commit();
    result = res[0]["id"].c_str();
};

void DBManager::store_plugin(pqxx::params params) {
    constexpr const int expected_params{ 7 };
    if (params.size() != expected_params) {
        throw std::exception();
    }
    constexpr const char *query {R"(
        INSERT INTO plugins (environment_id, name, status, update, version, update_version, auto_update)
        VALUES ($1, $2, $3, $4, $5, $6, $7)
        ON CONFLICT (name, environment_id)
        DO UPDATE SET
           	status = EXCLUDED.status,
           	update = EXCLUDED.update,
           	version = EXCLUDED.version,
           	update_version = EXCLUDED.update_version,
           	auto_update = EXCLUDED.auto_update;
        )"};
    try {
        pqxx::work worker {db_conn};
        worker.exec( query, params );
        worker.commit();
    } catch(std::exception const &e) {
        throw e;
    }
}
