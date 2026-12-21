target_sources(
    core
    PUBLIC
        FILE_SET publicHeaders
            TYPE HEADERS
            FILES
                common_definitions.hpp
                common_functions.hpp
                common_traits.hpp
                eigen_formatter.hpp
                error_code.hpp
                errors.hpp
                formatter_helper.hpp
                namespaces.hpp
                return_types.hpp
    PRIVATE errors.cpp common_functions.cpp
)
