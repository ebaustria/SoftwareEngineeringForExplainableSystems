#include <ros/ros.h>
#include <delivery_bot_explainer/InitService.h>

bool begin_movement(delivery_bot_explainer::InitService::Request  &req, delivery_bot_explainer::InitService::Response &res) {
    ROS_INFO("Moving to human_A...");
    return true;
}

int main(int argc, char **argv) {
    ros::init(argc, argv, "delivery_bot");
    ros::NodeHandle n;

    ros::ServiceServer service = n.advertiseService("init", begin_movement);
    ROS_WARN("Ready to deliver objects.");
    ros::spin();
    return 0;
}