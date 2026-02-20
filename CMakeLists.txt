add_library(pel
        integer.c
)

target_include_directories(pel
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

add_library(pel::pel ALIAS pel)
