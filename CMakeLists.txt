cmake_minimum_required(VERSION 3.12)

# I'm removing the hot-reload because I'm mad at VisualStudio right now

project("PsyCat" VERSION 1.0.2)

execute_process(
    COMMAND python "MakeBootstrap.py" 
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    RESULT_VARIABLE resultVar
)

message("MakeBootstrap.py result: " ${resultVar})

add_executable(PsyCatTest "test/Test.c")

set_property(TARGET PsyCatTest PROPERTY C_STANDARD 99)
