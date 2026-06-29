cmake_minimum_required(VERSION 3.20)
project(course_selection_system C)

set(CMAKE_C_STANDARD 11)

include_directories(include)

add_executable(course_selection_system
        src/main.c
        src/record.c
        src/linked_list.c
        src/avl_tree.c
        src/hash_table.c
        src/query.c
        src/statistics.c
        src/data_generator.c
        src/performance.c
        )

if(WIN32)
    target_link_libraries(course_selection_system psapi)
endif()