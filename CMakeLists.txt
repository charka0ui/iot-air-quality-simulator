cmake_minimum_required(VERSION 3.10)

project(iot-air-quality-simulator CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra)
endif()

add_executable(simulator
    src/main.cpp
    src/Server.cpp
    src/Sensor.cpp
    src/Statistics.cpp
    src/Temperature.cpp
    src/Humidity.cpp
    src/Sound.cpp
    src/Light.cpp
    src/Scheduler.cpp
)

find_package(Threads REQUIRED)
target_link_libraries(simulator PRIVATE Threads::Threads)

# The web dashboard reads data.js from the working directory, so it has to sit
# next to the executable.
file(COPY ${CMAKE_SOURCE_DIR}/web/dashboard.html DESTINATION ${CMAKE_BINARY_DIR})
