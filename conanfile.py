# pylint: disable-all

import os

from conan import ConanFile
from conan.tools.build import check_min_cppstd
from conan.tools.cmake import CMake, CMakeToolchain


class CentipedeRecipe(ConanFile):
    name = "centipede"
    version = "0.0.1"

    license = "MIT"
    author = "Yanzhao Wang"
    url = "https://github.com/YanzhaoW/centipede.cpp"
    description = "A C++ implementation of the Millepede method."
    topics = ("Calibration", "Physics", "Experiment", "alignment")

    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeConfigDeps"

    options = {
        "shared": [True, False],
        "fPIC": [True, False],
        "enable_libassert": [True, False],
    }
    default_options = {"shared": True, "fPIC": True, "enable_libassert": True}

    exports_sources = "CMakeLists.txt", "cmake/*", "source/*"

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        cmake = CMake(self)
        cmake.install()

    def package_info(self):
        self.cpp_info.defines = ["EIGEN_RUNTIME_NO_MALLOC"]
        if self.options.enable_libassert:
            self.cpp_info.defines.append("KJ_STD_COMPAT")
            self.cpp_info.defines.append("HAS_LIBASSERT")
            self.cpp_info.defines.append("LIBASSERT_LOWERCASE")
        self.cpp_info.libs = ["centipede"]

    def requirements(self):
        self.requires("magic_enum/0.9.7")  # type: ignore
        # self.requires("cli11/2.6.0")  # type: ignore
        self.requires("eigen/5.0.1", transitive_headers=True)  # type: ignore
        self.requires("libassert/2.2.1", transitive_headers=True)  # type: ignore
        self.requires("capnproto/1.5.0", options={"with_openssl": False})  # type: ignore

        if (
            "CMAKE_ENABLE_LIB_BUILD" in os.environ
            and os.environ["CMAKE_ENABLE_LIB_BUILD"] == "OFF"
        ):
            self.requires("cxxopts/3.3.1")  # type: ignore
            self.requires("spdlog/1.16.0", options={"use_std_fmt": True, "no_exceptions": True})  # type: ignore
            self.requires("glaze/7.8.4")  # type: ignore
            self.requires("sol2/3.5.0")  # type: ignore

        # Conditions on cmake variables set from cmake/project_options
        if (
            "CMAKE_ENABLE_TEST" in os.environ
            and os.environ["CMAKE_ENABLE_TEST"] == "ON"
        ):
            self.requires("gtest/1.17.0")  # type: ignore

    def generate(self):
        tc = CMakeToolchain(self)
        tc.user_presets_path = ""
        tc.cache_variables["ENABLE_LIBASSERT"] = bool(
            self.options["enable_libassert"]
        )
        tc.cache_variables["ENABLE_STATIC"] = not bool(self.options["shared"])
        tc.cache_variables["BUILD_TESTING"] = False
        tc.cache_variables["ENABLE_LIB_BUILD"] = True

        tc.generate()
