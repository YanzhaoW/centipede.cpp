target_sources(
    core
    PUBLIC
        FILE_SET publicHeaders
            TYPE HEADERS
            FILES
                common_traits.hpp
                eigen_formatter.hpp
                errors.hpp
                error_code.hpp
                return_types.hpp
    PRIVATE errors.cpp
)
