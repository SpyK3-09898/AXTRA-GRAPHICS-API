

cmake_minimum_required(VERSION 3.23)

project(Axtra
    VERSION 1.0.0
    LANGUAGES C CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(AXTRA_INSTALL_PREFIX "" CACHE PATH "Axtra installation directory")

if(AXTRA_INSTALL_PREFIX STREQUAL "")
    if(WIN32)
        set(AXTRA_INSTALL_PREFIX "$ENV{LOCALAPPDATA}/AXTRA-LIB")
    elseif(APPLE)
        set(AXTRA_INSTALL_PREFIX "$ENV{HOME}/Library/Developer/AXTRA-LIB")
    elseif(UNIX)
        set(AXTRA_INSTALL_PREFIX "$ENV{HOME}/.local/AXTRA-LIB")
    endif()
endif()

set(CMAKE_INSTALL_PREFIX "${AXTRA_INSTALL_PREFIX}" CACHE PATH "Axtra installation directory" FORCE)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(AXTRA_BUILD_TESTS "Build Axtra tests" ON)

find_package(Vulkan REQUIRED)

file(MAKE_DIRECTORY
    "${PROJECT_SOURCE_DIR}/test"
    "${PROJECT_SOURCE_DIR}/test/bin"
)

file(GLOB AXTRA_TEST_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/test/*.cpp"
)

add_library(Axtra INTERFACE)

add_library(AXTRA::Axtra ALIAS Axtra)

target_compile_features(Axtra INTERFACE cxx_std_20)

target_include_directories(Axtra
    INTERFACE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(Axtra
    INTERFACE
        Vulkan::Vulkan
)

install(
    TARGETS Axtra
    EXPORT AxtraTargets
)

if(AXTRA_BUILD_TESTS AND AXTRA_TEST_SOURCES)
    add_executable(AxtraTest
        ${AXTRA_TEST_SOURCES}
    )

    target_link_libraries(AxtraTest
        PRIVATE AXTRA::Axtra
    )

    set_target_properties(AxtraTest PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/test/bin"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${PROJECT_SOURCE_DIR}/test/bin"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${PROJECT_SOURCE_DIR}/test/bin"
        RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${PROJECT_SOURCE_DIR}/test/bin"
        RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${PROJECT_SOURCE_DIR}/test/bin"
    )
endif()

install(
    DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
    EXPORT AxtraTargets
    FILE AxtraTargets.cmake
    NAMESPACE AXTRA::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Axtra
)

configure_package_config_file(
    cmake/AxtraConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/AxtraConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Axtra
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/AxtraConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/AxtraConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/AxtraConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Axtra
)
