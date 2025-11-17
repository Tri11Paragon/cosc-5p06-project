cmake_minimum_required(VERSION 3.31)

macro(sanitizers target_name)
    if (${ENABLE_ADDRSAN} MATCHES ON)
        target_compile_options(${target_name} PRIVATE -fsanitize=address)
        target_link_options(${target_name} PRIVATE -fsanitize=address)
    endif ()

    if (${ENABLE_UBSAN} MATCHES ON)
        target_compile_options(${target_name} PRIVATE -fsanitize=undefined)
        target_link_options(${target_name} PRIVATE -fsanitize=undefined)
    endif ()

    if (${ENABLE_TSAN} MATCHES ON)
        target_compile_options(${target_name} PRIVATE -fsanitize=thread)
        target_link_options(${target_name} PRIVATE -fsanitize=thread)
    endif ()
endmacro()

macro(compile_options target_name)
    #    if (NOT ${MOLD} STREQUAL MOLD-NOTFOUND)
    #        target_link_options(${target_name} PUBLIC -fuse-ld=mold)
    #    endif ()

    target_compile_options(${target_name} PRIVATE -Wall -Wextra -Wpedantic -Wno-comment)
    target_link_options(${target_name} PRIVATE -Wall -Wextra -Wpedantic -Wno-comment)
    sanitizers(${target_name})
endmacro()

project(step2 VERSION 0.0.1)

option(ENABLE_ADDRSAN "Enable the address sanitizer" OFF)
option(ENABLE_UBSAN "Enable the ub sanitizer" OFF)
option(ENABLE_TSAN "Enable the thread data race sanitizer" OFF)
option(BUILD_STEP2_EXAMPLES "Build example programs. This will build with CTest" OFF)
option(BUILD_STEP2_TESTS "Build test programs. This will build with CTest" OFF)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

add_subdirectory(lib/blt)

set(CMAKE_MODULE_PATH $ENV{OMNETPP_ROOT}/cmake)
set(INET_DIR $ENV{INET_ROOT}/)

# INet ned files are unlikely to change. We can copy them at generation time.
file(COPY ${INET_DIR}/examples DESTINATION ${CMAKE_BINARY_DIR}/inet)
file(COPY ${INET_DIR}/src/inet DESTINATION ${CMAKE_BINARY_DIR})
file(COPY ${CMAKE_SOURCE_DIR}/omnetpp.ini DESTINATION ${CMAKE_BINARY_DIR})

# ned_defs folder might change between runs. Building should depend on copying the folder.
add_custom_command(
        OUTPUT "ned_defs"
        COMMAND "cp" "-r" "${CMAKE_CURRENT_SOURCE_DIR}/ned_defs" "${CMAKE_BINARY_DIR}/"
        COMMENT "Copying ned defs"
        DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/ned_defs"
        VERBATIM
)

find_package(OmnetPP REQUIRED)

include_directories(${OMNETPP_INCLUDE_DIR})
include_directories(include/)
include_directories(${INET_DIR}/src)

link_directories(${INET_DIR}/out/clang-release/src)

set(PROJECT_MSG_DIR "${CMAKE_CURRENT_SOURCE_DIR}/messages")
file(GLOB_RECURSE PROJECT_BUILD_FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE PROJECT_MSG_FILES "${PROJECT_MSG_DIR}/*.msg")

find_program(MSGTOOL_EXEC
        NAMES opp_msgtool
        HINTS "$ENV{OMNETPP_ROOT}/bin"
)

if (NOT MSGTOOL_EXEC)
    message(FATAL_ERROR "opp_msgtool not found. Ensure OMNeT++ is installed and OMNETPP_ROOT is set.")
endif ()

set(GENERATED_MSG_DIR "${CMAKE_BINARY_DIR}/generated/messages")
file(MAKE_DIRECTORY "${GENERATED_MSG_DIR}")

set(GENERATED_MSG_SRCS)
set(GENERATED_MSG_HEADERS)
foreach (MSG_FILE IN LISTS PROJECT_MSG_FILES)
    get_filename_component(MSG_STEM "${MSG_FILE}" NAME_WE)
    set(SRC_CPP "${PROJECT_MSG_DIR}/${MSG_STEM}_m.cc")
    set(SRC_HPP "${PROJECT_MSG_DIR}/${MSG_STEM}_m.h")

    set(OUT_CPP "${GENERATED_MSG_DIR}/src/${MSG_STEM}_m.cc")
    set(OUT_HPP "${GENERATED_MSG_DIR}/include/${MSG_STEM}_m.h")

    add_custom_command(
            OUTPUT "${SRC_CPP}" "${SRC_HPP}"
            WORKING_DIRECTORY ${GENERATED_MSG_DIR}
            COMMAND "${MSGTOOL_EXEC}" "cpp" "${MSG_FILE}"
            DEPENDS "${MSG_FILE}"
            COMMENT "Generating message code for ${MSG_STEM}.msg"
            VERBATIM
    )

    add_custom_command(
            OUTPUT "${OUT_HPP}"
            COMMAND "mv" "${SRC_HPP}" "${GENERATED_MSG_DIR}/include"
            DEPENDS "${SRC_HPP}"
            COMMENT "Moving message header for ${MSG_STEM}.msg"
            VERBATIM
    )

    add_custom_command(
            OUTPUT "${OUT_CPP}"
            COMMAND "mv" "${SRC_CPP}" "${GENERATED_MSG_DIR}/src"
            DEPENDS "${SRC_CPP}"
            COMMENT "Moving message code for ${MSG_STEM}.msg"
            VERBATIM
    )

    list(APPEND GENERATED_MSG_SRCS "${OUT_CPP}")
    list(APPEND GENERATED_MSG_HEADERS "${OUT_HPP}")
endforeach ()

message("${OMNETPP_LIBRARIES}")

add_executable(step2 ${PROJECT_BUILD_FILES})

compile_options(step2)

target_link_libraries(step2 PRIVATE BLT INET)
target_link_libraries(step2 PUBLIC OmnetPP::main OmnetPP::qtenv OmnetPP::envir OmnetPP::sim OmnetPP::common OmnetPP::eventlog OmnetPP::layout)

add_custom_target(copy_neds ALL DEPENDS "ned_defs")
add_dependencies(step2 copy_neds)

if (GENERATED_MSG_SRCS)
    add_custom_target(generate_messages ALL DEPENDS ${GENERATED_MSG_SRCS} ${GENERATED_MSG_HEADERS})
    add_dependencies(step2 generate_messages)
    target_sources(step2 PRIVATE ${GENERATED_MSG_SRCS})
    target_include_directories(step2 PRIVATE "${GENERATED_MSG_DIR}/include")
endif ()


if (${BUILD_STEP2_EXAMPLES})

endif ()

if (BUILD_STEP2_TESTS)

endif ()
