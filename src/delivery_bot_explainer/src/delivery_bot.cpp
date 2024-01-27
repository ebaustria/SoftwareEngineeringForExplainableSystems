#include <ros/ros.h>
#include <delivery_bot_explainer_msgs/InitService.h>


int main(int argc, char **argv) {
    ros::init(argc, argv, "delivery_bot");
    ros::NodeHandle nh;
    ros::ServiceClient init_client = nh.serviceClient<delivery_bot_explainer_msgs::InitService>("init");

    ROS_WARN("[DELIVERY_BOT] Ready to deliver objects");
    delivery_bot_explainer_msgs::InitService request;

    init_client.waitForExistence();

    ROS_WARN("[DELIVERY_BOT] Requesting goal from nav_director...");
    if (init_client.call(request)) {
        ROS_WARN("[DELIVERY_BOT] Goal received");
    } else {
        ROS_ERROR("[DELIVERY_BOT] Failed to call service init");
        return 1;
    }

    ros::spin();
    return 0;
}