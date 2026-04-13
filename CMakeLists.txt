cmake_minimum_required(VERSION 3.15)
project(UnicodeToBijoy LANGUAGES CXX RC)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(UnicodeToBijoy WIN32
    src/main.cpp
    src/converter.cpp
    src/mapping_tables.cpp
    src/app.rc
)

target_compile_definitions(UnicodeToBijoy PRIVATE UNICODE _UNICODE)
if(MSVC)
    target_compile_options(UnicodeToBijoy PRIVATE /utf-8)
endif()
target_include_directories(UnicodeToBijoy PRIVATE src)
target_link_libraries(UnicodeToBijoy PRIVATE comctl32)
