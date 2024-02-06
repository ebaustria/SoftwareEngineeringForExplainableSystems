#include <ros/ros.h>
#include <behaviortree_cpp/bt_factory.h>
#include <geometry_msgs/PoseStamped.h>
#include <go_to_table.h>
#include <scan_table.h>
#include <pick_up_object.h>
#include <pick_up_substitute.h>
#include <check_unsearched_tables.h>
#include <tree_loader.h>

using namespace BT;

int main(int argc, char **argv) {
    ros::init(argc, argv, "bt_node");
    ros::NodeHandle nh;

    BehaviorTreeFactory factory;
    UnsearchedTableChecker unsearched_table_checker;

    RegisterRosAction<GoToTable>(factory, "GoToTable", nh);
    factory.registerNodeType<ScanTable>("ScanTable");
    factory.registerNodeType<PickUpObject>("PickUpObject");
    factory.registerNodeType<PickUpSubstitute>("PickUpSubstitute");
    factory.registerSimpleCondition("CheckUnsearchedTables", [&](TreeNode&){ return unsearched_table_checker.check(); });

    auto main_tree = TreeLoader::create_tree(factory);

    NodeStatus status = NodeStatus::IDLE;

    while (ros::ok() && (status == NodeStatus::IDLE || status == NodeStatus::RUNNING)) {
        ros::spinOnce();
        status = main_tree.tickOnce();
        std::cout << status << std::endl;
        ros::Duration sleep_time(0.01);
        sleep_time.sleep();
    }

    return 0;
}