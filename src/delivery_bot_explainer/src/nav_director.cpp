#include <ros/ros.h>
#include <geometry_msgs/PoseStamped.h>

int main(int argc, char **argv) {
    ros::init(argc, argv, "nav_director");
    ros::NodeHandle nh;

    //ros::ServiceClient init_client = nh.serviceClient()
    ros::Publisher pub_nav = nh.advertise<geometry_msgs::PoseStamped>(
            "/move_base_simple/goal", 1000);
    ros::Rate loop_rate(5);

    // geometry_msgs::PoseStamped human_A, human_B, Table_1, Table_2;
    geometry_msgs::PoseStamped human_A;

    human_A.header.stamp = ros::Time::now();
    human_A.header.frame_id = "map";

    human_A.pose.position.x = -2.0;
    human_A.pose.position.y = 2.91;
    human_A.pose.position.z = 0.0;

    human_A.pose.orientation.x = 0.0;
    human_A.pose.orientation.y = 0.0;
    human_A.pose.orientation.z = 0.921;
    human_A.pose.orientation.w = 0.390;

    int num = 0;

    while (ros::ok()) {
        ROS_WARN("Requesting movement from delivery bot...");
        pub_nav.publish(human_A);
        ros::spinOnce();
        ros::Duration(0.5).sleep();
        loop_rate.sleep();
        num++;
    }

    return 0;
}













