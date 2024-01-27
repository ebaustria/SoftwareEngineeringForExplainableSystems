#include <ros/ros.h>
#include <geometry_msgs/PoseStamped.h>
#include <delivery_bot_explainer_msgs/InitService.h>


bool send_goal(delivery_bot_explainer_msgs::InitService::Request  &req, delivery_bot_explainer_msgs::InitService::Response &res) {
    ROS_WARN("[NAV_DIRECTOR] Sending goal to delivery_bot...");

    res.goal.header.stamp = ros::Time::now();
    res.goal.header.frame_id = "map";

    res.goal.pose.position.x = -2.0;
    res.goal.pose.position.y = 2.91;
    res.goal.pose.position.z = 0.0;

    res.goal.pose.orientation.x = 0.0;
    res.goal.pose.orientation.y = 0.0;
    res.goal.pose.orientation.z = 0.921;
    res.goal.pose.orientation.w = 0.390;
    return true;
}

int main(int argc, char **argv) {
    ros::init(argc, argv, "nav_director");
    ros::NodeHandle nh;
    ros::ServiceServer server = nh.advertiseService("init", send_goal);
    ROS_WARN("[NAV_DIRECTOR] Ready to send goals to delivery_bot");

    ros::spin();
    return 0;
}
