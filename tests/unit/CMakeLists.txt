add_executable(test_align
    test_align.c
)

target_link_libraries(test_align
    PRIVATE kernel_common
)

add_test(
    NAME align_test
    COMMAND test_align
)
