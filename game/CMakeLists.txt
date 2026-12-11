add_executable(VoidGame
    src/main.cpp
)

target_link_libraries(VoidGame PRIVATE VoidEngine)
target_compile_options(VoidGame PRIVATE -Wall -Wextra -Wpedantic)