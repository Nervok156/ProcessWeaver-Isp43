cmake_minimum_required(VERSION 3.20)
project(ProcessWeaver VERSION 0.1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

message(STATUS "Building ProcessWeaver ${PROJECT_VERSION}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")

set(SQLITE_DIR ${CMAKE_SOURCE_DIR}/src/third_party/sqlite)

set(SOURCES
    src/main.cpp
    src/core/Event.cpp
    src/core/EventLog.cpp
    src/core/Roles.cpp
    src/git/GitCli.cpp
    src/storage/Database.cpp
    src/storage/EventStore.cpp
    src/mining/Metrics.cpp
    src/mining/ProcessGraph.cpp
    src/issues/IssuesImporter.cpp
    src/conformance/ProcessModel.cpp
    src/conformance/DslParser.cpp
    src/conformance/ConformanceChecker.cpp
    src/conformance/Rules.cpp
    src/report/HtmlReport.cpp
    src/report/HtmlReport.cpp
    src/simulation/WhatIf.cpp
    ${SQLITE_DIR}/sqlite3.c
)

add_executable(ProcessWeaver ${SOURCES})

target_include_directories(ProcessWeaver PRIVATE 
    src
    ${SQLITE_DIR}
)

# На Windows дополнительно ничего не нужно для sqlite3 amalgamation
if(UNIX)
    target_link_libraries(ProcessWeaver PRIVATE pthread dl)
endif()