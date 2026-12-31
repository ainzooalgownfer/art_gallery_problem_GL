cmake_minimum_required(VERSION 3.15)
project(art_gallery_problem CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# tous les headers (racine + algos/), pour qu'ils apparaissent dans l'IDE
file(GLOB HEADERS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/*.h ${CMAKE_SOURCE_DIR}/algos/*.h)

add_executable(test_couverture test/test.cpp ${HEADERS})

# HiGHS (solveur PL), installe dans C:/highs
find_package(highs REQUIRED HINTS "C:/highs")
target_link_libraries(test_couverture PRIVATE highs::highs)

# copie highs.dll a cote de l'exe pour qu'il se lance
add_custom_command(TARGET test_couverture POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "C:/highs/bin/highs.dll" $<TARGET_FILE_DIR:test_couverture>)
