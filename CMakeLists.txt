# Generated from DD99XX (0.11.0) by tools/export_public; do not edit here: changes are made in DD99XX.
cmake_minimum_required(VERSION 3.24)
project(
    dd99xx_scope
    VERSION 0.1.0
    HOMEPAGE_URL "https://github.com/Delta-dev-99/dd99xx_scope"
    LANGUAGES CXX
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(DD99XX_SCOPE_TESTS "Build and register the tests of dd99xx_scope" ${PROJECT_IS_TOP_LEVEL})
option(DD99XX_SCOPE_INSTALL "Generate the install rules of dd99xx_scope" ON)

add_library(dd99xx_scope INTERFACE)
add_library(dd99xx::scope ALIAS dd99xx_scope)
add_library(dd99xx::scope::hosted ALIAS dd99xx_scope) # the name of the same target inside DD99XX
set_target_properties(dd99xx_scope PROPERTIES EXPORT_NAME scope)
target_include_directories(
    dd99xx_scope INTERFACE "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>" "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)
target_compile_features(dd99xx_scope INTERFACE cxx_std_23)

if(DD99XX_SCOPE_INSTALL)
    set(_config_dir "${CMAKE_INSTALL_LIBDIR}/cmake/dd99xx_scope")
    install(
        TARGETS dd99xx_scope
        EXPORT dd99xx_scope_targets
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    )
    install(DIRECTORY include/ DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}" FILES_MATCHING PATTERN "*.hpp")
    install(EXPORT dd99xx_scope_targets NAMESPACE dd99xx:: FILE dd99xx_scopeTargets.cmake DESTINATION "${_config_dir}")
    configure_package_config_file(
        cmake/dd99xx_scopeConfig.cmake.in "${CMAKE_CURRENT_BINARY_DIR}/dd99xx_scopeConfig.cmake"
        INSTALL_DESTINATION "${_config_dir}"
    )
    # 0.x releases are compatible within a minor version, later ones within a major version
    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/dd99xx_scopeConfigVersion.cmake" COMPATIBILITY SameMinorVersion ARCH_INDEPENDENT
    )
    install(
        FILES "${CMAKE_CURRENT_BINARY_DIR}/dd99xx_scopeConfig.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/dd99xx_scopeConfigVersion.cmake"
        DESTINATION "${_config_dir}"
    )
    install(FILES LICENSE NOTICE DESTINATION "${CMAKE_INSTALL_DATADIR}/doc/dd99xx_scope")
endif()

if(DD99XX_SCOPE_TESTS)
    enable_testing()
    add_library(dd99xx_scope_test_check INTERFACE)
    target_include_directories(dd99xx_scope_test_check INTERFACE test_support)

    # every header compiles on its own: one translation unit per header (fails the build, not a test)
    file(GLOB_RECURSE _headers RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/include" CONFIGURE_DEPENDS include/*.hpp)
    set(_header_checks "")
    foreach(header IN LISTS _headers)
        string(MAKE_C_IDENTIFIER "${header}" id)
        set(src "${CMAKE_CURRENT_BINARY_DIR}/header_checks/${id}.cpp")
        file(CONFIGURE OUTPUT "${src}" CONTENT "#include <${header}>\n")
        list(APPEND _header_checks "${src}")
    endforeach()
    add_library(dd99xx_scope_header_checks OBJECT ${_header_checks})
    target_link_libraries(dd99xx_scope_header_checks PRIVATE dd99xx::scope)

    foreach(
        test IN ITEMS
        tests/scope_exit_test.cpp
        tests/versioning_test.cpp
    )
        get_filename_component(stem "${test}" NAME_WE)
        add_executable(dd99xx_scope_test--${stem} "${test}")
        target_link_libraries(dd99xx_scope_test--${stem} PRIVATE dd99xx::scope dd99xx_scope_test_check)
        add_test(NAME "scope:${stem}" COMMAND dd99xx_scope_test--${stem})
    endforeach()
endif()
