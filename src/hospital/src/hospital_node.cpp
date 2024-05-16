#include <ros/ros.h>
#include <behaviortree_cpp/bt_factory.h>
#include "tree_loader.h"

using namespace BT;

int main(int argc, char* argv[])
{
    ros::init(argc, argv, "hospital_node");
    ros::NodeHandle nh;

	BehaviorTreeFactory factory;

	factory.registerSimpleAction("SomeSimpleActionNode", [](TreeNode&){ return NodeStatus::SUCCESS; });

    TreeLoader::register_trees(factory);

    ROS_INFO("Hello, World!");

    ros::spin();
}