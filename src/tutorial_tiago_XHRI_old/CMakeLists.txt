cmake_minimum_required(VERSION 2.8.3)
project(tiago_gazebo_XHRI_old)
find_package(catkin REQUIRED COMPONENTS
	roscpp
	sensor_msgs
	std_msgs
	visualization_msgs
	#	tf
	#	tf_conversions
	message_generation)

catkin_package()

# foreach(dir config launch scripts)
#     install(DIRECTORY ${dir}/
#         DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}/${dir})
# endforeach(dir)

# install(PROGRAMS scripts/tuck_arm.py
#         DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION})
