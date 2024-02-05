cmake_minimum_required(VERSION 3.5)

project(explainer_bt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(
    include
)

if(CATKIN_DEVEL_PREFIX OR CATKIN_BUILD_BINARY_PACKAGE)
    find_package(catkin REQUIRED COMPONENTS behaviortree_cpp)
    catkin_package(
        INCLUDE_DIRS include
        LIBRARIES world_state go_to_table tree_loader
        CATKIN_DEPENDS behaviortree_cpp
    )

    add_library(world_state
        src/world_state.cpp
    )
    target_link_libraries(world_state
        ${catkin_LIBRARIES}
    )

    add_library(go_to_table
        src/go_to_table.cpp
    )
    target_link_libraries(go_to_table
        ${catkin_LIBRARIES}
    )

    add_library(tree_loader
        src/tree_loader.cpp
    )
    target_link_libraries(tree_loader
        ${catkin_LIBRARIES}
    )

    add_executable(explainer_bt main.cpp)
    target_include_directories(explainer_bt PRIVATE ${catkin_INCLUDE_DIRS})
    target_link_libraries(explainer_bt ${catkin_LIBRARIES} world_state go_to_table)
endif()