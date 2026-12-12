add_library(VoidEngine STATIC
    src/core/Engine.cpp
    src/core/TerminalGuard_posix.cpp
    src/core/Logger.cpp
)

target_include_directories(VoidEngine
    PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Sıkı derleyici uyarıları (hataları erken yakalamak için)
target_compile_options(VoidEngine PRIVATE -Wall -Wextra -Wpedantic)