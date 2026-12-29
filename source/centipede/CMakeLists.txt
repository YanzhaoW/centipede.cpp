if(ENABLE_STATIC)
    add_library(core STATIC)
else()
    add_library(core SHARED)
endif()
add_library(centipede::centipede ALIAS core)
target_compile_features(core PUBLIC cxx_std_26)
target_compile_options(core PRIVATE ${common_compile_flags})
set_target_properties(core PROPERTIES OUTPUT_NAME centipede)
target_compile_definitions(core PUBLIC KJ_STD_COMPAT)
target_compile_definitions(
    core
    PRIVATE
        CENTIPEDE_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
        CENTIPEDE_VERSION_MINOR=${PROJECT_VERSION_MINOR}
        CENTIPEDE_VERSION_PATCH=${PROJECT_VERSION_PATCH}
)

target_sources(
    core
    PUBLIC
        FILE_SET publicHeaders
            TYPE HEADERS
            BASE_DIRS ${CMAKE_SOURCE_DIR}/source
            FILES centipede.hpp
    PRIVATE
        FILE_SET privateHeaders
            TYPE HEADERS
            BASE_DIRS ${CMAKE_BINARY_DIR}/source ${CMAKE_SOURCE_DIR}/source
)

target_link_libraries(core PUBLIC Eigen3::Eigen)
target_link_libraries(
    core
    PRIVATE magic_enum::magic_enum CapnProto::capnp
)

if(libassert_FOUND)
    message(STATUS "Libassert is available")
    target_link_libraries(core PUBLIC libassert::assert)
    target_compile_definitions(core PUBLIC HAS_LIBASSERT LIBASSERT_LOWERCASE)
endif()

add_subdirectory(util)
add_subdirectory(data)
add_subdirectory(core)
add_subdirectory(writer)
add_subdirectory(reader)

if(NOT ENABLE_LIB_BUILD)
    add_subdirectory(cli)
endif()

if(ENABLE_COVERAGE)
    target_compile_options(core PUBLIC --coverage)
    target_link_options(core PUBLIC --coverage)
endif()

if(ENABLE_SAN STREQUAL "none")
    message(STATUS "All sanitizers are disabled.")
else()
    set(SANITIZER_NAMES "address;undefined;thread")
    if(ENABLE_SAN IN_LIST SANITIZER_NAMES)
        target_compile_options(
            core
            PUBLIC -fno-omit-frame-pointer -fsanitize=${ENABLE_SAN}
        )
        target_link_options(core PUBLIC -fsanitize=${ENABLE_SAN})
    else()
        message(
            FATAL_ERROR
            "ENABLE_SAN is evaluated to \"${ENABLE_SAN}\",\
            which is not in the list \"{${SANITIZER_NAMES}}\""
        )
    endif()
endif()
