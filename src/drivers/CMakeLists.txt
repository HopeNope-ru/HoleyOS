list(APPEND CMAKE_MESSAGE_CONTEXT "drivers") # when enabled by the cmake --log-context

message(STATUS "proccessed drivers...")

set(files)

file(GLOB_RECURSE files "${CMAKE_CURRENT_SOURCE_DIR}/*.c")

message(STATUS "DIR: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "FILES: ${files}")

add_library(drivers STATIC ${files})

target_link_libraries(drivers PRIVATE arch_config)

target_link_libraries(kernel PRIVATE drivers)

target_include_directories(drivers PRIVATE
    ${CMAKE_SOURCE_DIR}/src/include
)

list(POP_BACK CMAKE_MESSAGE_CONTEXT)
