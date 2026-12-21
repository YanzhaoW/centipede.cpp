# public dependencies:
find_package(Eigen3 REQUIRED CONFIG)
find_package(magic_enum REQUIRED CONFIG)

if(NOT ENABLE_LIB_BUILD)
    # private dependencies:
    find_package(cxxopts REQUIRED CONFIG)
    find_package(spdlog REQUIRED CONFIG)
    find_package(glaze REQUIRED)
    find_package(sol2 REQUIRED)
endif()

find_package(CapnProto REQUIRED)

if(BUILD_TESTING)
    find_package(GTest CONFIG REQUIRED)
endif()

if(ENABLE_LIBASSERT)
    find_package(libassert REQUIRED)
endif()
