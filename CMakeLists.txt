cmake_minimum_required(VERSION 3.20)
project(aoc_2026 LANGUAGES CXX)

include(FetchContent)

FetchContent_Declare(
  fmt
  GIT_REPOSITORY https://github.com/fmtlib/fmt
  GIT_TAG        e69e5f977d458f2650bb346dadf2ad30c5320281) # 10.2.1
FetchContent_MakeAvailable(fmt)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(AOC_DIR "11_sprawling_warehouse")

add_executable(${PROJECT_NAME} ${AOC_DIR}/main.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE fmt::fmt)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E env AOC_DIR=${AOC_DIR} $<TARGET_FILE:${PROJECT_NAME}>
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running ${AOC_DIR}/${PROJECT_NAME}..."
    VERBATIM
)