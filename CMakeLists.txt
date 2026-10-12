cmake_minimum_required(VERSION 3.15)
project(M2OEP)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(main main.cpp MortalityTable.cpp
        Policy.cpp
        Policy.h
        PolicyHolder.cpp
        PolicyHolder.h
        Portfolio.cpp
        Portfolio.h
        TermLife.cpp
        TermLife.h
        WholeLife.cpp
        WholeLife.h
        Annuity.cpp
        Annuity.h
        Sex.cpp)


file(COPY mortality_table.csv DESTINATION ${CMAKE_BINARY_DIR})
