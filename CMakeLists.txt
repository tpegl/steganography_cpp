cmake_minimum_required(VERSION 3.18)
project(Steganography LANGUAGES CXX)

get_property(languages GLOBAL PROPERTY ENABLED_LANGUAGES)
message("languages: ${languages}")

set(CMAKE_BUILD_TYPE Debug)
# if(NOT CMAKE_BUILD_TYPE)
#     set(CMAKE_BUILD_TYPE Release)
# endif()

set(CFLAGS "-ffunction-sections -fdata-sections")
set(CMAKE_CXX_FLAGS )

include(CheckIPOSupported)
check_ipo_supported(RESULT supported OUTPUT error)

find_package(PNG REQUIRED)
find_package(JPEG REQUIRED)

if(NOT TARGET spdlog)
    find_package(spdlog REQUIRED)
endif()

file(GLOB MAIN_FILES "main.cpp")
file(GLOB SOURCE_FILES "src/*.cpp")
file(GLOB HEADER_FILES "include/*.h")
file(GLOB PNG_INCLUDES "${PROJECT_SOURCE_DIR}/deps/png++/*.hpp")
file(GLOB JPEG_FILES "${PROJECT_SOURCE_DIR}/deps/jpeg++/jpeg++.h" "${PROJECT_SOURCE_DIR}/deps/jpeg++/jpeg++.cpp")

add_executable(${PROJECT_NAME} ${MAIN_FILES} ${SOURCE_FILES} ${HEADER_FILES} ${PNG_INCLUDES} ${JPEG_FILES})
target_link_libraries(${PROJECT_NAME} PRIVATE PNG::PNG JPEG::JPEG dl spdlog::spdlog_header_only)

target_include_directories(${PROJECT_NAME} PRIVATE ${LIBPNG_INCLUDE_DIRS})

# if(supported)
#     message(STATUS "IPO / LTO enabled")
#     set_property(TARGET ${PROJECT_NAME} PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
# else()
#     message(STATUS "IPO / LTO not supported: ${error}")
# endif()