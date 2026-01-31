cmake_minimum_required(VERSION 4.2)
project(ParticleHydrodynamics)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

add_executable(BouncingBalls main.cpp
        src/Ball.cpp
        src/Ball.h
        src/Objects.cpp
        src/Objects.h
        src/Util/AppContext.cpp
        src/Util/AppContext.h
        src/Util/particleNeighbor.h
)
target_link_libraries(BouncingBalls PRIVATE SDL3::SDL3)