cmake_minimum_required(VERSION 3.21)
project(cadpp VERSION 0.5.3 LANGUAGES CXX)

option(CADPP_BUILD_EXAMPLES "Build examples" ON)
option(CADPP_BUILD_TESTS "Build tests" OFF)
option(CADPP_ENABLE_VIEWER "Enable future viewer targets" OFF)
option(CADPP_ENABLE_JSON "Enable optional nlohmann_json support when available" ON)
option(CADPP_INSTALL "Generate install and CMake package targets" ON)

set(CADPP_USE_VENDORED_SPDLOG OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Eigen3 REQUIRED CONFIG)
find_package(fmt REQUIRED CONFIG)
find_package(spdlog QUIET CONFIG)

if(NOT TARGET spdlog::spdlog)
    include(FetchContent)
    set(CADPP_USE_VENDORED_SPDLOG ON)

    set(SPDLOG_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
    set(SPDLOG_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(SPDLOG_BUILD_BENCH OFF CACHE BOOL "" FORCE)
    set(SPDLOG_INSTALL OFF CACHE BOOL "" FORCE)
    set(SPDLOG_FMT_EXTERNAL OFF CACHE BOOL "" FORCE)
    set(SPDLOG_USE_STD_FORMAT ON CACHE BOOL "" FORCE)

    FetchContent_Declare(
        spdlog
        GIT_REPOSITORY https://github.com/gabime/spdlog.git
        GIT_TAG v1.14.1
    )
    FetchContent_MakeAvailable(spdlog)
endif()

if(CADPP_ENABLE_JSON)
    find_package(nlohmann_json QUIET CONFIG)
endif()

# OCCT package layouts vary by installation.
# This starter assumes a discoverable OpenCASCADE package or module.
find_package(OpenCASCADE REQUIRED)

if(DEFINED OpenCASCADE_INCLUDE_DIRS)
    set(CADPP_OCCT_INCLUDE_DIRS ${OpenCASCADE_INCLUDE_DIRS})
elseif(DEFINED OpenCASCADE_INCLUDE_DIR)
    set(CADPP_OCCT_INCLUDE_DIRS ${OpenCASCADE_INCLUDE_DIR})
else()
    set(CADPP_OCCT_INCLUDE_DIRS "")
endif()

if(DEFINED OpenCASCADE_LIBRARIES)
    set(CADPP_OCCT_LIBRARIES ${OpenCASCADE_LIBRARIES})
elseif(TARGET OpenCASCADE::OpenCASCADE)
    set(CADPP_OCCT_LIBRARIES OpenCASCADE::OpenCASCADE)
else()
    message(FATAL_ERROR "Could not determine OCCT link libraries from find_package(OpenCASCADE).")
endif()

# Homebrew OCCT can reference an older versioned libtbb dylib (e.g. libtbb.12.11.dylib)
# that no longer exists after TBB upgrades. In that case, examples fail to link.
if(APPLE AND CADPP_BUILD_EXAMPLES)
    set(CADPP_MISSING_TBB_DYLIBS "")

    foreach(_occt_lib IN LISTS CADPP_OCCT_LIBRARIES)
        if(_occt_lib MATCHES ".*/libtbb[^/]*\\.[0-9]+\\.[0-9]+\\.dylib$" AND NOT EXISTS "${_occt_lib}")
            list(APPEND CADPP_MISSING_TBB_DYLIBS "${_occt_lib}")
            continue()
        endif()

        set(_occt_lib_path "")
        if(TARGET ${_occt_lib})
            get_target_property(_occt_lib_path ${_occt_lib} IMPORTED_LOCATION_RELEASE)
            if(NOT _occt_lib_path)
                get_target_property(_occt_lib_path ${_occt_lib} IMPORTED_LOCATION)
            endif()
        elseif(EXISTS "${_occt_lib}")
            set(_occt_lib_path "${_occt_lib}")
        endif()

        if(_occt_lib_path AND EXISTS "${_occt_lib_path}")
            execute_process(
                COMMAND otool -L "${_occt_lib_path}"
                OUTPUT_VARIABLE _occt_deps
                ERROR_QUIET
                OUTPUT_STRIP_TRAILING_WHITESPACE
            )

            string(
                REGEX MATCHALL
                "/opt/homebrew/opt/tbb/lib/libtbb\\.[0-9]+\\.[0-9]+\\.dylib"
                _required_tbb_dylibs
                "${_occt_deps}"
            )

            foreach(_tbb_dylib IN LISTS _required_tbb_dylibs)
                if(NOT EXISTS "${_tbb_dylib}")
                    list(APPEND CADPP_MISSING_TBB_DYLIBS "${_tbb_dylib}")
                endif()
            endforeach()
        endif()
    endforeach()

    if(CADPP_MISSING_TBB_DYLIBS)
        list(REMOVE_DUPLICATES CADPP_MISSING_TBB_DYLIBS)
        set(CADPP_BUILD_EXAMPLES OFF CACHE BOOL "Build examples" FORCE)
        message(WARNING
            "CADPP_BUILD_EXAMPLES was requested, but OCCT depends on missing TBB dylib(s): "
            "${CADPP_MISSING_TBB_DYLIBS}. Examples are auto-disabled. "
            "Fix by reinstalling tbb and opencascade via Homebrew."
        )
    endif()
endif()

add_library(cadpp
    src/core/Logger.cpp
    src/geom/Axis.cpp
    src/geom/Plane.cpp
    src/geom/Transform.cpp
    src/math/Expression.cpp
    src/geometry/Curve2D.cpp
    src/geometry/Curve3D.cpp
    src/geometry/BSplineCurve2D.cpp
    src/geometry/BSplineCurve3D.cpp
    src/geometry/Surface.cpp
    src/geometry/BSplineSurface.cpp
    src/topology/Shape.cpp
    src/topology/Primitives.cpp
    src/sketch/Sketch.cpp
    src/ops/Boolean.cpp
    src/ops/Feature.cpp
    src/select/Query.cpp
    src/io/StepIO.cpp
    src/io/StlIO.cpp
    src/diagnostics/ShapeAnalysis.cpp
    src/healing/Healing.cpp
    src/param/Document.cpp
    src/param/Evaluator.cpp
    src/ai/Interpreter.cpp
    src/kernel_occt/OccBuilders.cpp
)

add_library(cadpp::cadpp ALIAS cadpp)

target_include_directories(cadpp
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
        ${CADPP_OCCT_INCLUDE_DIRS}
    PRIVATE
        ${PROJECT_SOURCE_DIR}
)

target_link_libraries(cadpp
    PUBLIC
        Eigen3::Eigen
        fmt::fmt
        spdlog::spdlog
        ${CADPP_OCCT_LIBRARIES}
)

if(TARGET nlohmann_json::nlohmann_json)
    target_link_libraries(cadpp PUBLIC nlohmann_json::nlohmann_json)
    target_compile_definitions(cadpp PUBLIC CADPP_HAS_NLOHMANN_JSON=1)
endif()

target_compile_features(cadpp PUBLIC cxx_std_20)
target_compile_definitions(cadpp PUBLIC SPDLOG_USE_STD_FORMAT=1)

if(CADPP_BUILD_EXAMPLES)
    add_executable(bracket_example examples/bracket_example.cpp)
    target_link_libraries(bracket_example PRIVATE cadpp)

    add_executable(parametric_bracket_example examples/parametric_bracket_example.cpp)
    target_link_libraries(parametric_bracket_example PRIVATE cadpp)

    add_executable(ai_program_example examples/ai_program_example.cpp)
    target_link_libraries(ai_program_example PRIVATE cadpp)

    add_executable(bspline_surface_example examples/bspline_surface_example.cpp)
    target_link_libraries(bspline_surface_example PRIVATE cadpp)

    add_executable(bspline_curve_example examples/bspline_curve_example.cpp)
    target_link_libraries(bspline_curve_example PRIVATE cadpp)

    add_executable(diagnostics_healing_example examples/diagnostics_healing_example.cpp)
    target_link_libraries(diagnostics_healing_example PRIVATE cadpp)
endif()

if(CADPP_BUILD_TESTS)
    enable_testing()

    add_executable(cadpp_smoke tests/smoke.cpp)
    target_link_libraries(cadpp_smoke PRIVATE cadpp)
    add_test(NAME cadpp_smoke COMMAND cadpp_smoke)

    add_executable(cadpp_expression tests/expression_smoke.cpp)
    target_link_libraries(cadpp_expression PRIVATE cadpp)
    add_test(NAME cadpp_expression COMMAND cadpp_expression)

    add_executable(cadpp_diagnostics tests/diagnostics_smoke.cpp)
    target_link_libraries(cadpp_diagnostics PRIVATE cadpp)
    add_test(NAME cadpp_diagnostics COMMAND cadpp_diagnostics)

    add_executable(cadpp_units tests/units_smoke.cpp)
    target_link_libraries(cadpp_units PRIVATE cadpp)
    add_test(NAME cadpp_units COMMAND cadpp_units)

    add_executable(cadpp_math_types tests/math_types_smoke.cpp)
    target_link_libraries(cadpp_math_types PRIVATE cadpp)
    add_test(NAME cadpp_math_types COMMAND cadpp_math_types)

    add_executable(cadpp_param_graph tests/param_graph_smoke.cpp)
    target_link_libraries(cadpp_param_graph PRIVATE cadpp)
    add_test(NAME cadpp_param_graph COMMAND cadpp_param_graph)

    add_executable(cadpp_topology_cast tests/topology_cast_smoke.cpp)
    target_link_libraries(cadpp_topology_cast PRIVATE cadpp)
    add_test(NAME cadpp_topology_cast COMMAND cadpp_topology_cast)

    add_executable(cadpp_bspline_surface_indexing tests/bspline_surface_indexing_smoke.cpp)
    target_link_libraries(cadpp_bspline_surface_indexing PRIVATE cadpp)
    add_test(NAME cadpp_bspline_surface_indexing COMMAND cadpp_bspline_surface_indexing)

    add_executable(cadpp_bspline_curve_interpolation tests/bspline_curve_interpolation_smoke.cpp)
    target_link_libraries(cadpp_bspline_curve_interpolation PRIVATE cadpp)
    add_test(NAME cadpp_bspline_curve_interpolation COMMAND cadpp_bspline_curve_interpolation)

    add_executable(cadpp_ai_units tests/ai_units_smoke.cpp)
    target_link_libraries(cadpp_ai_units PRIVATE cadpp)
    add_test(NAME cadpp_ai_units COMMAND cadpp_ai_units)

    add_executable(cadpp_typed_param_units tests/typed_param_units_smoke.cpp)
    target_link_libraries(cadpp_typed_param_units PRIVATE cadpp)
    add_test(NAME cadpp_typed_param_units COMMAND cadpp_typed_param_units)

    add_executable(cadpp_typed_api_compile tests/typed_api_compile_smoke.cpp)
    target_link_libraries(cadpp_typed_api_compile PRIVATE cadpp)
    add_test(NAME cadpp_typed_api_compile COMMAND cadpp_typed_api_compile)
endif()

if(CADPP_INSTALL AND NOT CADPP_USE_VENDORED_SPDLOG)
    include(GNUInstallDirs)
    include(CMakePackageConfigHelpers)

    install(TARGETS cadpp
        EXPORT cadppTargets
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    )

    install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

    install(EXPORT cadppTargets
        NAMESPACE cadpp::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cadpp
    )

    configure_package_config_file(
        cmake/cadppConfig.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/cadppConfig.cmake
        INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cadpp
    )

    write_basic_package_version_file(
        ${CMAKE_CURRENT_BINARY_DIR}/cadppConfigVersion.cmake
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
    )

    install(FILES
        ${CMAKE_CURRENT_BINARY_DIR}/cadppConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/cadppConfigVersion.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/cadpp
    )
endif()

if(CADPP_INSTALL AND CADPP_USE_VENDORED_SPDLOG)
    message(WARNING
        "CADPP_INSTALL is enabled, but spdlog is being fetched via FetchContent. "
        "Install/export targets are skipped in this mode. Install a system spdlog package "
        "to re-enable exported install targets."
    )
endif()
