cmake_minimum_required(VERSION 3.28)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_TYPE Debug)

set(SOURCE_DIR source)
set(EXE_NAME SHODAN)
set(PROJECT_NAME SHODAN)

project(
    ${PROJECT_NAME}
    LANGUAGES CXX
    VERSION 1.0
)


file(GLOB CORE_SOURCES ${SOURCE_DIR}/**/*.cpp)

# set(SOURCES
#     main.cpp
#     base64-en-de-code/base64.cpp
#     NetHandler/NetHandler.cpp
#     Header/Header.cpp
#     SSHigma/SSHigma.cpp
#     SSHigma/error.cpp
#     jdb/jdb.cpp
# )

add_executable(${EXE_NAME} ${CORE_SOURCES} ${SOURCE_DIR}/main.cpp)

# Finding shit
find_package(LIBSSH  REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(PkgConfig REQUIRED)

pkg_check_modules(LIBPQXX REQUIRED libpqxx)

# Linking shit
target_link_libraries(${EXE_NAME} PRIVATE ssh)

target_include_directories(${EXE_NAME} PRIVATE ${LIBPQXX_INCLUDE_DIRS})
# This is only needed when PostGres is installed twice
target_link_directories(${EXE_NAME} PRIVATE /opt/homebrew/Cellar/libpqxx/7.10.1/lib)
target_link_libraries(${EXE_NAME} PRIVATE ${LIBPQXX_LIBRARIES})

if(OPENSSL_FOUND)
    target_link_libraries(${EXE_NAME} PUBLIC OpenSSL::SSL OpenSSL::Crypto)
    target_include_directories(${EXE_NAME} PUBLIC ${OPENSSL_INCLUDE_DIR})
endif()

target_compile_features(${EXE_NAME} PUBLIC cxx_std_20)
