include(FetchContent)
FetchContent_Declare(Catch2
    URL https://codeload.github.com/catchorg/Catch2/tar.gz/refs/tags/v3.8.1
    URL_HASH SHA256=18b3f70ac80fccc340d8c6ff0f339b2ae64944782f8d2fca2bd705cf47cadb79
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(Catch2)
add_executable(walk_tests grid_tests.cpp simulation_tests.cpp interval_tests.cpp harmonic_tests.cpp command_tests.cpp)
target_link_libraries(walk_tests PRIVATE walk_core Catch2::Catch2WithMain)
include("${catch2_SOURCE_DIR}/extras/Catch.cmake")
catch_discover_tests(walk_tests)
foreach(mode IN ITEMS success errors)
    add_test(NAME cli_${mode} COMMAND ${CMAKE_COMMAND}
        -Dexe=$<TARGET_FILE:walk> -Dmap=${PROJECT_SOURCE_DIR}/examples/corridor.map
        -Dmode=${mode} -P ${CMAKE_CURRENT_SOURCE_DIR}/check_cli.cmake)
endforeach()
