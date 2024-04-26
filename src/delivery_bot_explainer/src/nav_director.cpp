#include <ros/ros.h>
#include <delivery_bot_explainer_msgs/GoalService.h>
#include <delivery_bot_explainer_msgs/OrderService.h>
#include <tf/transform_listener.h>


bool send_goal(delivery_bot_explainer_msgs::GoalService::Request  &req, delivery_bot_explainer_msgs::GoalService::Response &res) {
    ROS_INFO("[NAV_DIRECTOR] Sending goal %s to delivery_bot...", req.person.data());
    res.goal.header.stamp = ros::Time::now();
    res.goal.header.frame_id = "map";

    if (req.person == "person_a") {
        res.goal.pose.position.x = -2.0;
        res.goal.pose.position.y = 2.91;
        res.goal.pose.position.z = 0.0;

        res.goal.pose.orientation.x = 0.0;
        res.goal.pose.orientation.y = 0.0;
        res.goal.pose.orientation.z = 0.921;
        res.goal.pose.orientation.w = 0.390;
    } else {
        res.goal.pose.position.x = -1.847;
        res.goal.pose.position.y = -0.925;
        res.goal.pose.position.z = 0.0;

        res.goal.pose.orientation.x = 0.0;
        res.goal.pose.orientation.y = 0.0;
        res.goal.pose.orientation.z = -0.617;
        res.goal.pose.orientation.w = 0.787;
    }
    return true;
}

bool send_order(delivery_bot_explainer_msgs::OrderService::Request  &req, delivery_bot_explainer_msgs::OrderService::Response &res) {
    if (req.person == "person_a") {
        res.item = "cola";
        res.category = "beverage";
    } else {
        res.item = "pringles";
        res.category = "snack";
    }
    return true;
}

int main(int argc, char **argv) {
    ros::init(argc, argv, "nav_director");
    ros::NodeHandle nh;
    tf::TransformListener listener;
    ros::Publisher pos_pub = nh.advertise<geometry_msgs::PoseStamped>("robot_position", 1000);
    ros::ServiceServer init_server = nh.advertiseService("init", send_goal);
    ros::ServiceServer order_server = nh.advertiseService("order_service", send_order);
    ROS_INFO("[NAV_DIRECTOR] Ready to send goals to delivery_bot");

    ros::Rate rate(4.0);
    while (ros::ok()) {
        tf::StampedTransform transform;
        try {
            listener.lookupTransform("/map", "/base_footprint", ros::Time(0), transform);
        }
        catch (tf::TransformException ex) {
            ROS_ERROR("%s", ex.what());
            ros::Duration(1.0).sleep();
        }

        geometry_msgs::PoseStamped position;

        position.header.stamp = ros::Time::now();
        position.header.frame_id = "base_footprint";

        position.pose.position.x = transform.getOrigin().x();
        position.pose.position.y = transform.getOrigin().y();
        position.pose.position.z = transform.getOrigin().z();

        position.pose.orientation.x = transform.getRotation().x();
        position.pose.orientation.y = transform.getRotation().y();
        position.pose.orientation.z = transform.getRotation().z();
        position.pose.orientation.w = transform.getRotation().w();

        ROS_INFO("[NAV_DIRECTOR] Sending position to delivery_bot...");
        pos_pub.publish(position);

        ros::spinOnce();
        rate.sleep();
    }

    return 0;
}
