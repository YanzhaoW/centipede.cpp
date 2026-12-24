#===================================io===============================

add_executable(integration_test_io test_io.cpp)

target_link_libraries(integration_test_io PRIVATE test_util)

add_test(
    NAME integration_test_io_proto
    COMMAND integration_test_io --io-format "proto" --filename "test.proto"
)

add_test(
    NAME integration_test_io_binary
    COMMAND integration_test_io --io-format "binary" --filename "test.bin"
)

add_test(
    NAME integration_test_io_binary_compat
    COMMAND
        bash -c
        "wget \"https://raw.githubusercontent.com/YanzhaoW/Millepede-II/refs/heads/cmake/tools/readMilleBinary.py\" \&\& python3 readMilleBinary.py --quiet \"test.bin\""
)

set_tests_properties(
    integration_test_io_binary_compat
    PROPERTIES DEPENDS integration_test_io_binary
)

#===================================eigen core===============================

if(mps_FOUND)
    message(STATUS "Testing with simulated data from mps is enabled!")
    add_executable(test_eigen test_eigen.cpp)

    target_link_libraries(
        test_eigen
        PRIVATE
            centipede::centipede
            mps::mps
            glaze::glaze
            cxxopts::cxxopts
            spdlog::spdlog
            magic_enum::magic_enum
    )

    target_compile_options(test_eigen PRIVATE ${COMPILE_OPTIONS})

    target_compile_definitions(test_eigen PRIVATE CXXOPTS_NO_EXCEPTIONS)

    add_test(NAME integration_test_eigen COMMAND test_eigen -n 10000)
    set_tests_properties(integration_test_eigen PROPERTIES TIMEOUT 60)
else()
    message(STATUS "Testing with simulated data from mps is disabled!")
endif()

#==============================================================================
