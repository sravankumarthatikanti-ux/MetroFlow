add_library(metroflow_dsa STATIC
    modules/01_hashing_sliding_window_two_pointers/src/string_hash_table.cpp
)
add_library(MetroFlow::DSA ALIAS metroflow_dsa)

target_include_directories(metroflow_dsa
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/modules/01_hashing_sliding_window_two_pointers/include
)
target_compile_features(metroflow_dsa PUBLIC cxx_std_20)
set_target_properties(metroflow_dsa PROPERTIES CXX_EXTENSIONS OFF)

if(MSVC)
    target_compile_options(metroflow_dsa PRIVATE /W4 /permissive-)
else()
    target_compile_options(metroflow_dsa PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(BUILD_TESTING)
    add_executable(metroflow_engine_smoke_test tests/engine_smoke_test.cpp)
    target_link_libraries(metroflow_engine_smoke_test PRIVATE MetroFlow::DSA)
    add_test(NAME metroflow.engine.smoke COMMAND metroflow_engine_smoke_test)

    if(METROFLOW_ENABLE_GTEST)
        find_package(GTest CONFIG QUIET)
        if(GTest_FOUND)
            add_executable(metroflow_engine_gtests tests/string_hash_table_gtest.cpp)
            target_link_libraries(metroflow_engine_gtests
                PRIVATE
                    MetroFlow::DSA
                    GTest::gtest_main
            )
            include(GoogleTest)
            gtest_discover_tests(metroflow_engine_gtests)
        else()
            message(STATUS "GoogleTest not found; no download attempted. The dependency-free smoke test remains enabled.")
        endif()
    endif()
endif()
