cmake_minimum_required(VERSION 3.16)

project(nfa-simulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(nfa-simulator
    main.cpp
    src/NFA.cpp
    include/NFA.h
    NFA.in
    NFA.out)

include_directories(include)
include(GNUInstallDirs)
install(TARGETS nfa-simulator
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
