#include <ros/ros.h>
#include <behaviortree_cpp/bt_factory.h>
#include <deque>
#include "task/task.h"
#include "scheduler/priority.h"
#include "scheduler/priority_scheduler.h"
#include "tree_loader.h"
#include "tree_nodes/some_simple_action_node.h"

using namespace BT;

void run(PriorityScheduler& priority_scheduler) {
    NodeStatus status = NodeStatus::IDLE;
    AbstractTask* current_task = nullptr;

    while (ros::ok() && !priority_scheduler.is_empty() && (status == NodeStatus::IDLE || status == NodeStatus::RUNNING)) {
        ros::spinOnce();

        // std::unique_lock<std::mutex> unique_lock(_mutex_priority_queue);

        // Only set new current task if last task is finished
        if (!current_task) {
            current_task = priority_scheduler.top();
        }
        status = current_task->tick_tree();

        Blackboard::Ptr blackboard = current_task->get_blackboard();
        std::vector<StringView> keys = blackboard->getKeys();

        if (!keys.empty() && blackboard->get<bool>("complete") && isStatusCompleted(status)) {
//        if (isStatusCompleted(status)) {
            AbstractTask* dequeued_task = priority_scheduler.dequeue();
            current_task = nullptr;
            std::cout << "Dequeuing task with name " << dequeued_task->name() << std::endl;
        }

        if (!priority_scheduler.is_empty()) {
            status = NodeStatus::IDLE;
        }

        ros::Duration sleep_time(0.01);
        sleep_time.sleep();
    }
}

int main(int argc, char* argv[]) {
    ros::init(argc, argv, "hospital_main");
    ros::NodeHandle nh;

    /* Behavior tree setup */
	BehaviorTreeFactory factory;
    factory.registerNodeType<SomeSimpleActionNode>("SomeSimpleActionNode");
    TreeLoader::register_trees(factory);

    /* Priority scheduler setup */
    PriorityScheduler priority_scheduler;
    Task task_a{"TaskA", Priority::LOW, factory};
    Task task_b{"TaskB", Priority::HIGH, factory};
    priority_scheduler.enqueue(&task_a);
    priority_scheduler.enqueue(&task_b);

    run(priority_scheduler);

    ROS_INFO("Tree execution finished.");

    return 0;
}