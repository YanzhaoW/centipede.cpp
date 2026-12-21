target_sources(
    core
    PUBLIC
        FILE_SET publicHeaders
            TYPE HEADERS
            FILES
                engines/base_engine.hpp
                engines/eigen_engine.hpp
                engines/engine_concept.hpp
                engines/engine_log.hpp
                engines/master_engine.hpp
                engines/par_id_map.hpp
                engines/result.hpp
                api.hpp
                config.hpp
)
target_compile_definitions(
    core
    PUBLIC
        # EIGEN_MATRIXBASE_PLUGIN="${CMAKE_CURRENT_SOURCE_DIR}/engines/eigen_matrix_base_addon.inc"
        EIGEN_RUNTIME_NO_MALLOC
)
