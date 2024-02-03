cmake_minimum_required(VERSION 3.5)

project(explainer_bt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(
    include
)

add_library(world_state
  src/world_state.cpp
)

add_executable(explainer_bt main.cpp)

if(CATKIN_DEVEL_PREFIX OR CATKIN_BUILD_BINARY_PACKAGE)

    find_package(catkin REQUIRED COMPONENTS behaviortree_cpp)
    catkin_package(CATKIN_DEPENDS behaviortree_cpp)
    target_include_directories(explainer_bt PRIVATE ${catkin_INCLUDE_DIRS})
    target_link_libraries(explainer_bt ${catkin_LIBRARIES} world_state)

else()

    find_package(behaviortree_cpp REQUIRED)
    target_link_libraries(explainer_bt BT::behaviortree_cpp world_state)

endif()