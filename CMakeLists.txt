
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

if(PROJECT_IS_TOP_LEVEL)
	set(AXTRA_BUILD_TESTS ON)
else()
	set(AXTRA_BUILD_TESTS OFF)
endif()

option(AXTRA_BUILD_TESTS "Build Axtra tests" ON)
option(AXTRA_ENABLE_SWIFTSHADER "Enable SwiftShader support" ON)

set(AXTRA_SWIFTSHADER_API_VERSION "1.0.5" CACHE STRING "SwiftShader Vulkan API version")

find_package(Vulkan REQUIRED)

set(GLFW_ROOT "${PROJECT_SOURCE_DIR}/external/dependencies/glfw/glfw-3.5.1.bin.WIN64")

add_library(glfw STATIC IMPORTED)

set_target_properties(glfw PROPERTIES
    IMPORTED_LOCATION "${GLFW_ROOT}/lib-mingw-w64/libglfw3.a"
    INTERFACE_INCLUDE_DIRECTORIES "${GLFW_ROOT}/include"
)

file(MAKE_DIRECTORY
    "${PROJECT_SOURCE_DIR}/test"
    "${PROJECT_SOURCE_DIR}/test/bin"
)

file(GLOB AXTRA_TEST_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/test/*.cpp"
    "${PROJECT_SOURCE_DIR}/test/*.c"
)

if(AXTRA_ENABLE_SWIFTSHADER)

    set(SWIFT_ROOT "${PROJECT_SOURCE_DIR}/external/lib/Swift")
    set(SWIFT_ARCH "")

    if(WIN32)

        set(SWIFT_SYSTEM_ARCH "${CMAKE_GENERATOR_PLATFORM}")

        if(SWIFT_SYSTEM_ARCH STREQUAL "")
            set(SWIFT_SYSTEM_ARCH "${CMAKE_SYSTEM_PROCESSOR}")
        endif()

        string(TOLOWER "${SWIFT_SYSTEM_ARCH}" SWIFT_SYSTEM_ARCH)

        if(SWIFT_SYSTEM_ARCH MATCHES "^(arm64|aarch64)$")
            set(SWIFT_ARCH "arm64")
        elseif(SWIFT_SYSTEM_ARCH MATCHES "^(x64|amd64|x86_64)$")
            set(SWIFT_ARCH "x86_64")
        else()
            message(FATAL_ERROR "Unsupported Windows architecture: ${SWIFT_SYSTEM_ARCH}")
        endif()

        set(SWIFT_LIBRARY "${SWIFT_ROOT}/Win/${SWIFT_ARCH}/vk_swiftshader.dll")

    elseif(APPLE)

        if(CMAKE_OSX_ARCHITECTURES)
            list(LENGTH CMAKE_OSX_ARCHITECTURES SWIFT_ARCH_COUNT)

            if(SWIFT_ARCH_COUNT GREATER 1)
                message(FATAL_ERROR "Universal macOS builds require separate SwiftShader configurations per architecture.")
            endif()

            list(GET CMAKE_OSX_ARCHITECTURES 0 SWIFT_SYSTEM_ARCH)
        else()
            set(SWIFT_SYSTEM_ARCH "${CMAKE_SYSTEM_PROCESSOR}")
        endif()

        string(TOLOWER "${SWIFT_SYSTEM_ARCH}" SWIFT_SYSTEM_ARCH)

        if(SWIFT_SYSTEM_ARCH MATCHES "^(arm64|aarch64)$")
            set(SWIFT_ARCH "arm64")
        elseif(SWIFT_SYSTEM_ARCH MATCHES "^(x86_64|amd64)$")
            set(SWIFT_ARCH "x86_64")
        else()
            message(FATAL_ERROR "Unsupported macOS architecture: ${SWIFT_SYSTEM_ARCH}")
        endif()

        set(SWIFT_LIBRARY "${SWIFT_ROOT}/MacOS/${SWIFT_ARCH}/libvk_swiftshader.dylib")

    elseif(UNIX)

        set(SWIFT_LIBRARY "${SWIFT_ROOT}/Linux/libvk_swiftshader.so")

    endif()

    if(EXISTS "${SWIFT_LIBRARY}")

        get_filename_component(SWIFT_LIBRARY_NAME "${SWIFT_LIBRARY}" NAME)
        set(SWIFT_INSTALL_DIR "${CMAKE_INSTALL_LIBDIR}/Axtra/SwiftShader")

        file(WRITE
            "${CMAKE_CURRENT_BINARY_DIR}/vk_swiftshader_icd.json"
            "{\n"
            "    \"file_format_version\": \"1.0.0\",\n"
            "    \"ICD\": {\n"
            "        \"library_path\": \"./${SWIFT_LIBRARY_NAME}\",\n"
            "        \"api_version\": \"${AXTRA_SWIFTSHADER_API_VERSION}\"\n"
            "    }\n"
            "}\n"
        )

        file(WRITE
            "${CMAKE_CURRENT_BINARY_DIR}/vk_swiftshader_icd_install.json"
            "{\n"
            "    \"file_format_version\": \"1.0.0\",\n"
            "    \"ICD\": {\n"
            "        \"library_path\": \"./${SWIFT_LIBRARY_NAME}\",\n"
            "        \"api_version\": \"${AXTRA_SWIFTSHADER_API_VERSION}\"\n"
            "    }\n"
            "}\n"
        )

        install(
            FILES "${SWIFT_LIBRARY}"
            DESTINATION "${SWIFT_INSTALL_DIR}"
        )

        install(
            FILES "${CMAKE_CURRENT_BINARY_DIR}/vk_swiftshader_icd_install.json"
            DESTINATION "${SWIFT_INSTALL_DIR}"
            RENAME vk_swiftshader_icd.json
        )

        message(STATUS "SwiftShader enabled")
        message(STATUS "SwiftShader architecture: ${SWIFT_ARCH}")
        message(STATUS "SwiftShader library: ${SWIFT_LIBRARY}")
        message(STATUS "SwiftShader ICD: ${CMAKE_CURRENT_BINARY_DIR}/vk_swiftshader_icd.json")

    else()

        message(WARNING "SwiftShader library not found: ${SWIFT_LIBRARY}")

    endif()

endif()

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
        PRIVATE
            AXTRA::Axtra
            glfw
    )

    set_target_properties(AxtraTest PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/test/bin"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${PROJECT_SOURCE_DIR}/test/bin"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${PROJECT_SOURCE_DIR}/test/bin"
        RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${PROJECT_SOURCE_DIR}/test/bin"
        RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${PROJECT_SOURCE_DIR}/test/bin"
    )

    target_compile_definitions(AxtraTest
        PRIVATE
            AXTRA_RELATIVE_PATH="../../"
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