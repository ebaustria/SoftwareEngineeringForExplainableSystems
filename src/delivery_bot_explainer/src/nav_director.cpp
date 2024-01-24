#include <ros/ros.h>
#include <geometry_msgs/PoseStamped.h>
#include <delivery_bot_explainer_msgs/InitService.h>

int main(int argc, char **argv) {
    ros::init(argc, argv, "nav_director");
    ros::NodeHandle nh;

    ros::ServiceClient init_client = nh.serviceClient<delivery_bot_explainer_msgs::InitService>("init");
    delivery_bot_explainer_msgs::InitService service;

    // geometry_msgs::PoseStamped human_A, human_B, Table_1, Table_2;
    service.request.pose.header.stamp = ros::Time::now();
    service.request.pose.header.frame_id = "map";

    service.request.pose.pose.position.x = -2.0;
    service.request.pose.pose.position.y = 2.91;
    service.request.pose.pose.position.z = 0.0;

    service.request.pose.pose.orientation.x = 0.0;
    service.request.pose.pose.orientation.y = 0.0;
    service.request.pose.pose.orientation.z = 0.921;
    service.request.pose.pose.orientation.w = 0.390;

    init_client.waitForExistence();

    ROS_WARN("[NAV_DIRECTOR] Requesting movement from delivery bot...");
    if (init_client.call(service)) {
        ROS_WARN("[NAV_DIRECTOR] Movement request acknowledged");
    } else {
        ROS_ERROR("[NAV_DIRECTOR] Failed to call service init");
        return 1;
    }

    return 0;
}













