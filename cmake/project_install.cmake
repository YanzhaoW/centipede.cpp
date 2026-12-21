if(NOT ENABLE_LIB_BUILD)
    install(TARGETS exe EXPORT centipede)
endif()

install(TARGETS core EXPORT centipede FILE_SET publicHeaders)

install(PACKAGE_INFO centipede EXPORT centipede VERSION ${PROJECT_VERSION})
