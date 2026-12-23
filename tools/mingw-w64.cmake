# toolchain of the MinGW-w64 cross compiler: programs for Windows, built on Linux
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86_64)

# compiler for C and for the resources of Windows
set(CMAKE_C_COMPILER x86_64-w64-mingw32-gcc-posix)
set(CMAKE_RC_COMPILER x86_64-w64-mingw32-windres)

# printf of the older C library knows %zu of C99 only with this definition, a learner has a package that needs nothing
set(CMAKE_C_FLAGS_INIT -D__USE_MINGW_ANSI_STDIO=1)

# programs come from this computer, libraries and headers from the cross compiler
set(CMAKE_FIND_ROOT_PATH /usr/x86_64-w64-mingw32)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
