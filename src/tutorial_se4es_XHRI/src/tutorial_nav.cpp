#include <ros/ros.h>
#include <geometry_msgs/PoseStamped.h>
#include <nav_msgs/Path.h>

int main(int argc, char **argv)
{
	ros::init(argc, argv, "tutorial_nav_publisher");
	ros::NodeHandle nh;

	ros::Publisher pub_nav = nh.advertise<nav_msgs::Path>("/move_base/GlobalPlanner/plan", 1000);
	ros::Rate loop_rate(2);

	nav_msgs::Path tutorial_path;
	geometry_msgs::PoseStamped human_A, human_B, Table_1, Table_2;

	human_A.header.frame_id = "map";

	human_A.pose.position.x = -2.0;
	human_A.pose.position.y = 2.91;
	human_A.pose.position.z = 0.0;

	human_A.pose.orientation.x = 0.0;
	human_A.pose.orientation.y = 0.0;
	human_A.pose.orientation.z = 0.921;
	human_A.pose.orientation.w = 0.390;

	tutorial_path.header.frame_id = "map";
	tutorial_path.poses.push_back(human_A);


	while (ros::ok()){
		pub_nav.publish(tutorial_path);
		ros::spinOnce();
		loop_rate.sleep();
	}

	
	return 0;
}













