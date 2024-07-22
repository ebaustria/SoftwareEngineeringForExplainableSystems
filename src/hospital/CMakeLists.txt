cmake_minimum_required(VERSION 3.0.2)
project(hospital LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

## Compile as C++11, supported in ROS Kinetic and newer
# add_compile_options(-std=c++11)

## Find catkin macros and libraries
## if COMPONENTS list like find_package(catkin REQUIRED COMPONENTS xyz)
## is used, also find other catkin packages
find_package(catkin REQUIRED COMPONENTS
  actionlib
  actionlib_msgs
  behaviortree_cpp
  roscpp
  rospy
  tf
  std_msgs
  gazebo_msgs
  hospital_msgs
  move_base_msgs
)

## System dependencies are found with CMake's conventions
# find_package(Boost REQUIRED COMPONENTS system)


## Uncomment this if the package has a setup.py. This macro ensures
## modules and global scripts declared therein get installed
## See http://ros.org/doc/api/catkin/html/user_guide/setup_dot_py.html
# catkin_python_setup()

################################################
## Declare ROS messages, services and actions ##
################################################

## To declare and build messages, services or actions from within this
## package, follow these steps:
## * Let MSG_DEP_SET be the set of packages whose message types you use in
##   your messages/services/actions (e.g. std_msgs, actionlib_msgs, ...).
## * In the file package.xml:
##   * add a build_depend tag for "message_generation"
##   * add a build_depend and a exec_depend tag for each package in MSG_DEP_SET
##   * If MSG_DEP_SET isn't empty the following dependency has been pulled in
##     but can be declared for certainty nonetheless:
##     * add a exec_depend tag for "message_runtime"
## * In this file (CMakeLists.txt):
##   * add "message_generation" and every package in MSG_DEP_SET to
##     find_package(catkin REQUIRED COMPONENTS ...)
##   * add "message_runtime" and every package in MSG_DEP_SET to
##     catkin_package(CATKIN_DEPENDS ...)
##   * uncomment the add_*_files sections below as needed
##     and list every .msg/.srv/.action file to be processed
##   * uncomment the generate_messages entry below
##   * add every package in MSG_DEP_SET to generate_messages(DEPENDENCIES ...)

## Generate messages in the 'msg' folder
# add_message_files(
#   FILES
#   Message1.msg
#   Message2.msg
# )

## Generate services in the 'srv' folder
# add_service_files(
#   FILES
#   Service1.srv
#   Service2.srv
# )

## Generate actions in the 'action' folder
# add_action_files(
#   FILES
#   Action1.action
#   Action2.action
# )

## Generate added messages and services with any dependencies listed here
# generate_messages(
#   DEPENDENCIES
#   actionlib_msgs#   std_msgs
# )

################################################
## Declare ROS dynamic reconfigure parameters ##
################################################

## To declare and build dynamic reconfigure parameters within this
## package, follow these steps:
## * In the file package.xml:
##   * add a build_depend and a exec_depend tag for "dynamic_reconfigure"
## * In this file (CMakeLists.txt):
##   * add "dynamic_reconfigure" to
##     find_package(catkin REQUIRED COMPONENTS ...)
##   * uncomment the "generate_dynamic_reconfigure_options" section below
##     and list every .cfg file to be processed

## Generate dynamic reconfigure parameters in the 'cfg' folder
# generate_dynamic_reconfigure_options(
#   cfg/DynReconf1.cfg
#   cfg/DynReconf2.cfg
# )

###################################
## catkin specific configuration ##
###################################
## The catkin_package macro generates cmake config files for your package
## Declare things to be passed to dependent projects
## INCLUDE_DIRS: uncomment this if your package contains header files
## LIBRARIES: libraries you create in this project that dependent projects also need
## CATKIN_DEPENDS: catkin_packages dependent projects also need
## DEPENDS: system dependencies of this project that dependent projects also need
catkin_package(
  INCLUDE_DIRS include
  LIBRARIES tree_loader kb_types robot_state hospital_state
  CATKIN_DEPENDS actionlib actionlib_msgs behaviortree_cpp roscpp rospy std_msgs hospital_msgs move_base_msgs
)

###########
## Build ##
###########

## Specify additional locations of header files
## Your package locations should be listed before other locations
include_directories(
  include
  ${catkin_INCLUDE_DIRS}
)

set(hospital_task_sources
  src/task/introduction_task.cpp
  src/task/escort_task.cpp
  src/task/simple_task.cpp
  src/task/check_patient_task.cpp
  src/task/cleaning_task.cpp
  src/task/movement_task.cpp
)

## Declare a C++ library
add_library(tree_loader
  src/core/tree_loader.cpp
)
target_link_libraries(tree_loader
  ${catkin_LIBRARIES}
)

add_library(kb_types include/knowledge_base/kb_types.h)
set_target_properties(kb_types PROPERTIES LINKER_LANGUAGE CXX)
target_include_directories(kb_types INTERFACE include ${catkin_INCLUDE_DIRS})
target_link_libraries(kb_types ${catkin_LIBRARIES})

add_library(hospital_scheduler src/scheduler/priority_scheduler.cpp)
target_link_libraries(hospital_scheduler kb_types ${catkin_LIBRARIES})

add_library(abstract_task src/task/abstract_task.cpp)
target_include_directories(abstract_task PUBLIC include ${catkin_INCLUDE_DIRS})
target_link_libraries(abstract_task PRIVATE kb_types ${catkin_LIBRARIES})

add_library(hospital_state src/knowledge_base/hospital_state.cpp)
target_include_directories(hospital_state PRIVATE include ${catkin_INCLUDE_DIRS})
target_link_libraries(hospital_state PRIVATE kb_types ${catkin_LIBRARIES})

add_library(robot_state src/knowledge_base/robot_state.cpp)
target_include_directories(robot_state PUBLIC include ${catkin_INCLUDE_DIRS})
target_link_libraries(robot_state PRIVATE kb_types hospital_scheduler abstract_task ${catkin_LIBRARIES})

add_library(knowledge_base src/knowledge_base/knowledge_base.cpp)
target_include_directories(knowledge_base PUBLIC include ${catkin_INCLUDE_DIRS})
target_link_libraries(knowledge_base PRIVATE kb_types hospital_state hospital_scheduler robot_state abstract_task ${catkin_LIBRARIES})

add_library(hospital_tasks ${hospital_task_sources})
target_link_libraries(hospital_tasks PRIVATE knowledge_base ${catkin_LIBRARIES})

add_library(initializer src/knowledge_base/initializer.cpp)
target_link_libraries(initializer PRIVATE hospital_tasks hospital_scheduler kb_types knowledge_base ${catkin_LIBRARIES})

add_library(tree_node_utils src/core/tree_node_utils.cpp)
target_link_libraries(tree_node_utils knowledge_base ${catkin_LIBRARIES})

add_library(nav_utils
  src/core/nav_utils.cpp
)
target_link_libraries(nav_utils
  knowledge_base
  ${catkin_LIBRARIES}
)

add_library(tree_nodes
  ${catkin_LIBRARIES}
  src/tree_nodes/introduction_action_node.cpp
  src/tree_nodes/idle_action_node.cpp
  src/tree_nodes/move_bot.cpp
  src/tree_nodes/start_point_condition.cpp
  src/tree_nodes/simple_task_action_node.cpp
  src/tree_nodes/handle_patient_request.cpp
  src/tree_nodes/clean_room.cpp
  src/tree_nodes/check_patient_registration.cpp
)
target_link_libraries(tree_nodes
  nav_utils
  tree_node_utils
  ${catkin_LIBRARIES}
)

#set(json_serializer_src
#  src/core/hospital_json_serializer.cpp
#  include/core/json.hpp
#)

## Declare a C++ executable
## With catkin_make all packages are built within a single CMake context
## The recommended prefix ensures that target names across packages don't collide
# add_executable(${PROJECT_NAME}_node src/hospital_node.cpp)

add_library(raw_explanation_server src/raw_explanation_server.cpp)
target_link_libraries(raw_explanation_server hospital_scheduler knowledge_base ${catkin_LIBRARIES})

#add_library(json_serializer_lib ${json_serializer_src})
#target_link_libraries(json_serializer_lib ${catkin_LIBRARIES})

######### Executables

add_executable(hospital_main src/main.cpp src/core/tree_loader.cpp)
target_include_directories(hospital_main PRIVATE ${catkin_INCLUDE_DIRS})
target_link_libraries(hospital_main ${catkin_LIBRARIES} tree_loader hospital_tasks abstract_task hospital_scheduler tree_nodes nav_utils knowledge_base initializer raw_explanation_server)

add_executable(movement_action_server src/movement_action_server.cpp)
target_include_directories(movement_action_server PRIVATE ${catkin_INCLUDE_DIRS}) # TODO: Why private?
target_link_libraries(movement_action_server ${catkin_LIBRARIES})

###########
## Test ###
###########

if(CATKIN_ENABLE_TESTING)
    catkin_add_gtest(hospital_scheduler-test test/scheduler/priority_scheduler_test.cpp)
    target_link_libraries(hospital_scheduler-test ${catkin_LIBRARIES} gtest gtest_main hospital_scheduler hospital_tasks abstract_task knowledge_base nav_utils tree_nodes tree_loader)
endif ()
