#include <cstddef>
#include <string.h>
#include <netdb.h>
#include <stdlib.h>
#include <stdio.h>
#include <sstream>
#include <format>
#include <iostream>
#include <array>
#include <thread>
#include <fstream>
#include <format>

#include "base64-en-de-code/base64.h"

#include "wpengine_endpoints.hpp"
#include "wpengine_info.hpp"

#include "NetHandler/NetHandler.hpp"
#include "Header/Header.hpp"
#include "SSHManager/SSHManager.h"
#include "DBManager/DBManager.h"
#include "Headers/Headers.hpp"

#include "json.hpp"

using json = nlohmann::json;

// This makes assumptions about many things
// like that "" will be handled correctly
void plugcheck(pqxx::params &params, auto &json, const char * value) {
    if (json.contains(value)) {
        params.append(json[value].template get<std::string>());
    }
    else {
        params.append("");
    }
}

int main() {
    char *WP_GUID;
    char *WP_PASS;

    WP_GUID = getenv("WP_GUID");
    WP_PASS = getenv("WP_PASS");

    if (WP_GUID == nullptr || WP_PASS == nullptr) {
        std::cerr << "You need to set the env variables: WP_GUID and WP_PASS. Check 1Pass \"SHODAN KEYS\"\nAlso if on mac use 'export [name]=[key]";
        return -1;
    }

    /*
     * Remember. three lines of code none
     * of which requires aquasition or
     * a internal state does NOT require
     * a class.
     */
    std::string auth{ std::format("{}:{}", WP_GUID, WP_PASS) };
    auth = base64_encode(auth, false);
    auth.insert(0, "Basic ");

    constexpr const char *connection_string{"dbname=SHODAN user=postgres password=CENSORED host=localhost port=5432"};

    // clean this shit up
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family   = AF_UNSPEC;  // Don't care ipv6
    hints.ai_socktype = SOCK_STREAM;// stream socket
    hints.ai_protocol = IPPROTO_TCP;// tcp protocol
    hints.ai_flags    = 0;


    Headers headers;
    headers.SetMethod("GET");
    headers.SetEndpoint("/v1/installs?offset=0");
    headers.SetVersion("HTTP/1.1");
    headers.SetHeader("Host", HOST);
    headers.SetHeader("Accept", "application/json");
    headers.SetHeader("Authorization", auth.c_str());
    headers.SetHeader("Connection", "close");

    NetHandler NetObj{ HOST, PORT, hints, headers };
    json json_res;
    json json_tmp;
    std::string next;

    do {
        NetObj.Send();
        std::cout << "something\n";
        json_tmp.clear();
        json_tmp = json::parse(NetObj.GetResponse());
        if (json_res.contains("results")) {
            json_res["results"].insert(
                json_res["results"].end(),
                json_tmp["results"].begin(),
                json_tmp["results"].end()
            );
        } else {
            json_res = json_tmp;
        }
        if (!json_tmp.contains("next")) { // handle this case better
            break;
        } else if (json_tmp["next"].empty()) {
            NetObj.ShutDown();
            break;
        }
        next = json_tmp["next"];
        json_res["next"] = json_tmp["next"];
        json_res["previous"] = json_tmp["previous"];
        std::size_t pos = next.find('/', next.find("://") + 3);
        std::string next_endpoint = (pos != std::string::npos) ? next.substr(pos) : "/";
        Headers *to_change = NetObj.GetHeaders();
        to_change->SetEndpoint(next_endpoint.c_str());
        std::cout << next_endpoint << "\n";
    } while (!next.empty());
    if (!json_res.contains("results")) {
        std::cerr << "The json response from wpengine did not contain a results field\n";
       return -1;
    }


    std::vector<std::thread> workers;

    for (const auto& item : json_res["results"]) {
        //start the threading here or some shit like that
        if (!item.contains("cname") || !item.contains("name")) {
            std::cerr << "Json object does not have a cname or name (unchanging domain)\n";
            continue;
        }

        // TODO use only the environment name and append the <env>
        constexpr const char * ssh_wp_net = "ssh_url_for_server"; // CENSORED
        std::string environment             {item["name"]};
        std::string ssh_domain              {environment.append(ssh_wp_net)};

        std::cout << "[current]: " << environment << "\n";

        DBManager db_client{connection_string};
        pqxx::params params {environment};
        std::string uuid;
        /*
         * Maybe even have two functions one which sets and one which gets
         * if the one which gets returns null, you can set it
         * now this would happen in cpp and not sql however
         * it might be more readable
         */
        db_client.get_uuid_if_not_set(params, uuid); // change the name of function to "set_if_not_get_uuid" or something

        const std::string command {"wp plugin list --format=json"};
        std::string pipe_res;
        try {
            SSHManager ssh_client(ssh_domain, environment, command);
            ssh_client.verify_knownhost(environment.c_str());
            ssh_client.authenticate();
            ssh_client.retrieve_plugin_info(pipe_res);
        } catch(std::exception const &e) {
            std::cerr << e.what() << "\n"; // TODO  a retry or continue; might be more suitable
            exit(-1);
        }

        // run the loop and database storage in a separate thread
        workers.emplace_back([th_pipe_res = std::move(pipe_res), th_uuid = std::move(uuid)] { // Make entire ssh happen in a multithreaded fassion
            json pluginlist;
            try {
                pluginlist = json::parse(th_pipe_res);
            } catch (std::exception &e) {
                std::cerr << e.what() << "\n";
                std::cerr << "caused by: " << th_uuid << "\n";
                // Handle this error
                return;
            }
            for (const auto& plugin_item : pluginlist) { // all are strings
                constexpr const int PARAM_COUNT{ 7 };
                pqxx::params params; // Rename from params its not clear what it is anymore
                params.reserve(PARAM_COUNT);
                params.append(th_uuid);
                plugcheck(params, plugin_item, "name"); // braindamage. Find a different way.
                plugcheck(params, plugin_item, "status");
                plugcheck(params, plugin_item, "update");
                plugcheck(params, plugin_item, "version");
                plugcheck(params, plugin_item, "update_version");
                plugcheck(params, plugin_item, "auto_update");
                try {
                    DBManager thread_connection{connection_string};
                    thread_connection.store_plugin(params);
                } catch (std::exception const &e ) {
                    std::cerr << e.what() << "\n";
                    // Handle the error TODO
                    exit(-1);
                }
            }// for const auto& plugin_item : pluginlist
            return;
        }); //thread
    }
    for (std::thread &t : workers) { // With a class for threads this becomes obsolete and can happen on deconstruction
        if (t.joinable())
            t.join();
    }
    return 0;
}
