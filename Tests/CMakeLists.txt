cmake_minimum_required(VERSION 3.20)
project(syringe_pump_tests)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include_directories(include)

set(SOURCES
    src/main.c
    src/get_volumetric_gain.c
    src/convert_to_ml_per_sec.c
    src/select_microstep.c
)

add_executable(tests
    ${SOURCES}
)