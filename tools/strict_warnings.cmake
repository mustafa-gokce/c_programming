# strict warnings as errors, CMake reads this file at the end of every project() call of tools/build.py
if (CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
    # warnings that GCC and Clang know, an int may count bytes, and a function without a prototype comes before L037
    set(COURSE_WARNINGS
        -Wall
        -Wextra
        -Wpedantic
        -pedantic-errors
        -Werror
        -Wconversion
        -Wno-sign-conversion
        -Wshadow
        -Wvla
        -Wstrict-prototypes
        -Wold-style-definition
        -Wfloat-equal
        -Wundef
        -Wredundant-decls
        -Wwrite-strings
        -Wpointer-arith
        -Wcast-qual
        -Wcast-align
        -Wformat=2
        -Wdisabled-optimization
        -Wmissing-include-dirs
        -Wno-missing-field-initializers
    )

    # warnings that only GCC knows
    if (CMAKE_C_COMPILER_ID STREQUAL "GNU")
        list(APPEND COURSE_WARNINGS
            -Wlogical-op
            -Wjump-misses-init
            -Wduplicated-cond
            -Wduplicated-branches
            -Wshift-overflow=2
            -Walloc-zero
            -Walloca
        )
    endif()
    add_compile_options(${COURSE_WARNINGS})
endif()
