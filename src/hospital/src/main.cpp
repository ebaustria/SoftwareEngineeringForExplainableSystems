#include <ros/ros.h>
#include <behaviortree_cpp/bt_factory.h>
#include <deque>
#include <task/idle_task.h>
#include <task/introduction_task.h>
#include <tree_nodes/idle_action_node.h>
#include <tree_nodes/introduction_action_node.h>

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

        // Only set new current task if last task is finished
        if (!current_task) {
            current_task = priority_scheduler.dequeue();
        }
        status = current_task->execute();

        Blackboard::Ptr blackboard = current_task->blackboard();
        std::vector<StringView> keys = blackboard->getKeys();

        /*
        if (!keys.empty() && blackboard->get<bool>("complete") && isStatusCompleted(status)) {
//        if (isStatusCompleted(status)) {
           // AbstractTask* dequeued_task = priority_scheduler.dequeue();
            current_task = nullptr;
        }
        */

        if(isStatusCompleted(status)) {
            current_task = nullptr;
        }

        if (!priority_scheduler.is_empty()) {
            status = NodeStatus::IDLE;
        }

        ros::Duration sleep_time(1);
        bool sleep = sleep_time.sleep();
    }
}

int main(int argc, char* argv[]) {
    ros::init(argc, argv, "hospital_main");
    ros::NodeHandle nh;

    /* Behavior tree setup */
    BehaviorTreeFactory factory;
    factory.registerNodeType<SomeSimpleActionNode>("SomeSimpleActionNode");
    factory.registerNodeType<IntroductionActionNode>("IntroductionActionNode");
    factory.registerNodeType<IdleActionNode>("IdleActionNode");
    TreeLoader::register_trees(factory);

    /* Priority scheduler setup */
    PriorityScheduler priority_scheduler;
    IdleTask idle_task("IdleTask", factory, &priority_scheduler);
    Task task_a("TaskA", Priority::MEDIUM, factory, &priority_scheduler);
    Task task_b("TaskB", Priority::HIGH, factory, &priority_scheduler);

    // TODO: Remove the next two (second) line to disable idle task and its functionality to create random tasks
    IntroductionTask introduction_task("IntroductionTask", factory, &priority_scheduler);
    priority_scheduler.enqueue(&idle_task);

    priority_scheduler.enqueue(&task_a);
    priority_scheduler.enqueue(&task_b);
    priority_scheduler.enqueue(&introduction_task);

    run(priority_scheduler);

    ROS_WARN("Tree execution finished!");

    return 0;
}