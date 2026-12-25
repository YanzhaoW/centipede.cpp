#===================================binary compat===================================

add_executable(integration_test_io_compat test_writer.cpp)

target_link_libraries(integration_test_io_compat PRIVATE centipede::centipede)

target_compile_options(integration_test_io_compat PRIVATE ${COMPILE_OPTIONS})

add_test(
    NAME integration_test_io_compat_data_gen
    COMMAND integration_test_io_compat
)
set_tests_properties(integration_test_io_compat_data_gen PROPERTIES TIMEOUT 10)

add_test(
    NAME integration_test_io_compat_res
    COMMAND
        bash -c
        "wget \"https://raw.githubusercontent.com/YanzhaoW/Millepede-II/refs/heads/cmake/tools/readMilleBinary.py\" \&\& python3 readMilleBinary.py --quiet \"output.bin\""
)

set_tests_properties(
    integration_test_io_compat_res
    PROPERTIES DEPENDS integration_test_io_compat_data_gen
)

#===================================binary===============================

add_executable(integration_test_io test_io.cpp)

add_test(NAME integration_io_test COMMAND integration_test_io)

target_link_libraries(
    integration_test_io
    PRIVATE
        centipede::centipede
        test_util
        cxxopts::cxxopts
        spdlog::spdlog
        magic_enum::magic_enum
)

target_compile_options(integration_test_io PRIVATE ${COMPILE_OPTIONS})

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
