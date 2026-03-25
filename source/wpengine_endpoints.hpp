#pragma once
// Define each endpoint as a string constant here

#define GET_STATUS                          "/status"                                          //The status of the WP Engine Public API
#define GET_SWAGGER                         "/swagger"                                         //The current swagger specification

//Accounts /accounts
#define GET_ACCOUNTS                        "/accounts"                                        //List your WP Engine accounts
#define GET_ACCOUNTS_ID                     "/accounts/{account_id}"                           //Get an account by ID
#define GET_ACCOUNTS_ID_USERS               "/accounts/{account_id}/account_users"             //List your account users
#define POST_ACCOUNTS_ID_USERS              "/accounts/{account_id}/account_users"            //Create a new account user
#define GET_ACCOUNTS_ID_ACCOUNT_USER_ID     "/accounts/{account_id}/account_users/{user_id}"   //Get an account user by ID
#define PATCH_ACCOUNTS_ID_ACCOUNT_USER_ID   "/accounts/{account_id}/account_users/{user_id}"   //Update an account user
#define DELETE_ACCOUNTS_ID_ACCOUNT_USER_ID  "/accounts/{account_id}/account_users/{user_id}"   //Delete an account user

//Sites /sites
#define GET_SITES       "/sites"           //List your sites
#define POST_SITES      "/sites"           //Create a new site
#define GET_SITES_ID    "/sites/{site_id}" //Get a site by ID
#define PATCH_SITES_ID  "/sites/{site_id}" //Change a site name
#define DELETE_SITES_ID "/sites/{site_id}" //Delete a site

//Installs /install
#define GET_INSTALLS        "/installs"             //List your WordPress installations
#define POST_INSTALLS       "/installs"             //Create a new WordPress installation
#define GET_INSTALLS_ID     "/installs/{install_id}" //Get an install by ID
#define DELETE_INSTALLS_ID  "/installs/{install_id}" //Delete an install by ID
#define PATCH_INSTALLS_ID   "/installs/{install_id}" //Update a WordPress installation

#define GET_INSTALLS_ID_SETTINGS_VALIDAIONFILE  "/installs/{install_id}/offload_settings/largefs_validation_file"  //Get the validation file needed to configure LargeFS
#define GET_INSTALLS_ID_SETTINGS_FILES          "/installs/{install_id}/offload_settings/files"                    //Get the offload settings for an install
#define POST_INSTALLS_ID_SETTINGS_FILES         "/installs/{install_id}/offload_settings/files"                    //Configure offload settings for an install
#define PATCH_INSTALLS_ID_SETTINGS_FILES        "/installs/{install_id}/offload_settings/files"                    //Update specific offload settings for an install

#define GET_INSTALLS_ID_DOMAINS                     "/installs/{install_id}/domains"                               //Get the domains for an install by install id
#define POST_INSTALLS_ID_DOMAINS                    "/installs/{install_id}/domains"                               //Add a new domain or redirect to an existing install
#define POST_INSTALLS_ID_DOMAINS_BULK               "/installs/{install_id}/domains/bulk"                          //Add multiple domains and redirects to an existing install
#define GET_INSTALLS_ID_DOMAINS_ID                  "/installs/{install_id}/domains/{domain_id}"                   //Get a specific domain for an install
#define PATCH_INSTALLS_ID_DOMAINS_ID                "/installs/{install_id}/domains/{domain_id}"                   //Update an existing domain for an install
#define DELETE_INSTALLS_ID_DOMAINS_ID               "/installs/{install_id}/domains/{domain_id}"                   //Delete a specific domain for an install
#define POST_INSTALLS_ID_DOMAINS_ID_STATUS          "/installs/{install_id}/domains/{domain_id}/check_status"      //Submit a status report for a domain
#define GET_POST_INSTALLS_ID_DOMAINS_ID_STATUS_ID   "/installs/{install_id}/domains/check_status/{report_id}"      //Retrieve a status report for a domain

#define GET_INSTALLS_ID_DOMAINS_ID_CERT     "/installs/{install_id}/domains/{domain_id}/ssl_certificate" //Get SSL certificate information for a domain

#define POST_INSTALLS_ID_BACKUP             "/installs/{install_id/backups"                //Requests a new backup of a WordPress installation
#define GET_INSTALLS_ID_BACKUP_ID           "/installs/{install_id}/backups/{backup_id}"   //Retrieves the status of a backup of a WordPress installation

#define POST_INSTALLS_ID_PURGECACHE         "/installs/{install_id}/purge_cache"           //Purge an install's cache

#define GET_USER                            "/user" //Get the current user

#define GET_SSHKEYS                         "/ssh_keys" //Get your SSH keys
#define POST_SSHKEYS                        "/ssh_keys" //Add a new SSH key
#define DELETE_SSHKEYS_ID                   "/ssh_keys/{ssh_key_id}" //Delete an existing SSH key
