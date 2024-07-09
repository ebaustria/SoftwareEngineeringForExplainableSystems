cmake_minimum_required(VERSION 3.0.2)
project(hospital_msgs)

## Compile as C++11, supported in ROS Kinetic and newer
# add_compile_options(-std=c++11)

find_package(catkin REQUIRED COMPONENTS
  geometry_msgs
  message_generation
  nav_msgs
  roscpp
  rospy
  std_msgs
  actionlib_msgs
)

################################################
## Declare ROS messages, services and actions ##
################################################

## Generate messages in the 'msg' folder
#add_message_files(
#    FILES
#    explainer_hospital_request.msg
#    explainer_hospital_response.msg
#    user_explainer_request.msg
#    user_explainer_response.msg
#)

## Generate services in the 'srv' folder
add_service_files(
  FILES
  GetParsedExplanation.srv
  GetRawExplanation.srv
)

## Generate actions in the 'action' folder
add_action_files(
    DIRECTORY action
    FILES MoveRobot.action
)

## Generate added messages and services with any dependencies listed here
generate_messages(
    DEPENDENCIES
    geometry_msgs
    nav_msgs
    std_msgs
    actionlib_msgs
)

###################################
## catkin specific configuration ##
###################################

catkin_package(
 CATKIN_DEPENDS geometry_msgs message_generation nav_msgs roscpp rospy std_msgs actionlib_msgs
)

###########
## Build ##
###########

## Specify additional locations of header files
## Your package locations should be listed before other locations
include_directories(
  ${catkin_INCLUDE_DIRS}
)
