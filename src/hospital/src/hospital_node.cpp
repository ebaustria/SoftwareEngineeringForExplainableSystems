#include <ros/ros.h>
#include <behaviortree_cpp/bt_factory.h>
#include <deque>
#include "task/task.h"
#include "scheduler/priority.h"
#include "tree_loader.h"
#include "tree_nodes/some_simple_action_node.h"

using namespace BT;

int main(int argc, char* argv[]) {
    ros::init(argc, argv, "hospital_node");
    ros::NodeHandle nh;

	BehaviorTreeFactory factory;

    factory.registerNodeType<SomeSimpleActionNode>("SomeSimpleActionNode");

    TreeLoader::register_trees(factory);
    Task task_a{"TreeA", Priority::LOW, factory};
    Task task_b{"TreeB", Priority::HIGH, factory};

    std::deque<Task*> task_queue;
    task_queue.push_back(&task_a);
    task_queue.push_back(&task_b);

    NodeStatus status = NodeStatus::IDLE;

    while (ros::ok() && !task_queue.empty() && (status == NodeStatus::IDLE || status == NodeStatus::RUNNING)) {
        ros::spinOnce();

        Task* current_task = task_queue.front();
        status = current_task->tick_tree();

        Blackboard::Ptr blackboard = current_task->get_blackboard();
        std::vector<StringView> keys = blackboard->getKeys();

        if (!keys.empty() && blackboard->get<bool>("complete") && isStatusCompleted(status)) {
//        if (isStatusCompleted(status)) {
            ROS_INFO("Popping task from queue.");
            task_queue.pop_front();
        }

        if (!task_queue.empty()) {
            status = NodeStatus::IDLE;
        }

        ros::Duration sleep_time(0.01);
        sleep_time.sleep();
    }

    ROS_INFO("Tree execution finished.");

    return 0;
}