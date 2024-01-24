#include <ros/ros.h>
#include <delivery_bot_explainer_msgs/InitService.h>

bool begin_movement(delivery_bot_explainer_msgs::InitService::Request  &req, delivery_bot_explainer_msgs::InitService::Response &res) {
    ROS_WARN("[DELIVERY_BOT] Moving to human_A...");
    res.ack = true;
    return true;
}

int main(int argc, char **argv) {
    ros::init(argc, argv, "delivery_bot");
    ros::NodeHandle n;

    ros::ServiceServer service = n.advertiseService("init", begin_movement);
    ROS_WARN("[DELIVERY_BOT] Ready to deliver objects.");
    ros::spin();
    return 0;
}