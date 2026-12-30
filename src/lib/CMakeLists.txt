list(APPEND CMAKE_MESSAGE_CONTEXT "libs") # when enabled by the cmake --log-context
message(STATUS "proccessed libs...")

add_library(libs STATIC 
    dtb.c
    common.c
)

target_link_libraries(libs PRIVATE arch_config)

target_link_libraries(kernel PRIVATE libs)

target_include_directories(libs PRIVATE
    ${CMAKE_SOURCE_DIR}/src/include
)

list(POP_BACK CMAKE_MESSAGE_CONTEXT)
