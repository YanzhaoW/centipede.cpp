target_sources(
    core
    PUBLIC
        FILE_SET publicHeaders
            TYPE HEADERS
            FILES entry.hpp entrypoint_base.hpp entrypoint.hpp ValueError.hpp
)
