#include <ros/ros.h>
#include <behaviortree_cpp/bt_factory.h>

int main(int argc, char* argv[])
{
    ros::init(argc, argv, "hospital_node");
    ros::NodeHandle nh;

	BehaviorTreeFactory factory;

	factory.registerSimpleAction("SomeSimpleActionNode", [](){ return NodeStatus::SUCCESS; });

    ROS_INFO("Hello, World!");

    ros::spin();
}