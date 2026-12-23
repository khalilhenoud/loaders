cmake_minimum_required(VERSION 3.22)

# set the project name
project(loaders VERSION 1.0)

add_subdirectory(../libpng libpng)

# add the executable
add_library(${PROJECT_NAME} SHARED
                  ./include/loaders/internal/module.h
			./source/loader_ase.c
			./source/loader_csv.c
			./source/loader_png.c
                  ./source/loader_map.c
                  ./source/loader_wad2.c
			./source/utils.c
      )

target_link_libraries(${PROJECT_NAME}
      PUBLIC library
      PRIVATE libpng)

target_include_directories(${PROJECT_NAME} PUBLIC
      "${PROJECT_SOURCE_DIR}/include"
      )