cmake_minimum_required(VERSION 3.5)

project(explainer_bt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CATKIN_DEVEL_PREFIX OR CATKIN_BUILD_BINARY_PACKAGE)
    find_package(catkin REQUIRED COMPONENTS roscpp rospy behaviortree_cpp actionlib actionlib_msgs delivery_bot_explainer_msgs)

    catkin_package(
        INCLUDE_DIRS include
        LIBRARIES world_state go_to_table tree_loader ros_action_node
        CATKIN_DEPENDS behaviortree_cpp delivery_bot_explainer_msgs actionlib_msgs
    )

    include_directories(
        include
        ../../devel/include
        ${catkin_INCLUDE_DIRS}
    )

    add_library(world_state
        src/world_state.cpp
    )
    target_link_libraries(world_state
        ${catkin_LIBRARIES}
    )

    add_library(tree_loader
        src/tree_loader.cpp
    )
    target_link_libraries(tree_loader
        ${catkin_LIBRARIES}
    )

    #add_library(ros_action_node
    #    src/ros_action_node.cpp
    #)
    #target_link_libraries(ros_action_node
    #    ${catkin_LIBRARIES}
    #)

    add_library(go_to_table
        src/go_to_table.cpp
    )
    target_link_libraries(go_to_table
        ${catkin_LIBRARIES}
    )

    add_executable(movement_action_server src/movement_action_server.cpp)
    target_include_directories(movement_action_server PRIVATE ${catkin_INCLUDE_DIRS})
    target_link_libraries(movement_action_server ${catkin_LIBRARIES})

    add_executable(bt_node src/bt_node.cpp)
    target_include_directories(bt_node PRIVATE ${catkin_INCLUDE_DIRS})
    target_link_libraries(bt_node ${catkin_LIBRARIES} world_state tree_loader go_to_table)
endif()