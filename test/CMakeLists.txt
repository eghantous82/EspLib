cmake_minimum_required(VERSION 3.14)

project(EspLibTests LANGUAGES CXX)

include(FetchContent)
include(CTest)
enable_testing()

FetchContent_Declare(
  ArduinoJson
  GIT_REPOSITORY https://github.com/bblanchon/ArduinoJson.git
    GIT_TAG        v7.4.2
)

FetchContent_MakeAvailable(ArduinoJson)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.15.2
)
FetchContent_MakeAvailable(googletest)

add_executable(api_tests
        ApiTests.cpp
        ../src/Api/GoogleScriptApi.cpp
        ../src/Api/MarketApi.cpp
        ../src/Api/MlbApi.cpp
        ../src/Api/NhlApi.cpp
)

target_compile_features(api_tests PRIVATE cxx_std_11)
target_include_directories(api_tests PRIVATE ../src)
target_link_libraries(api_tests PRIVATE gmock_main ArduinoJson)

include(GoogleTest)
gtest_discover_tests(api_tests)
