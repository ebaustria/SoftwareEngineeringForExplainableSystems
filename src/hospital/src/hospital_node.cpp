#include <ros/ros.h>

int main(int argc, char* argv[])
{
    ros::init(argc, argv, "hospital_node");

    ros::NodeHandle nh;

    ROS_INFO("Hello, World!");

    ros::spin();
}