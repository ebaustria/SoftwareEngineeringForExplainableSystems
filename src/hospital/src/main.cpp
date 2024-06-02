#include <ros/ros.h>
#include <behaviortree_cpp/bt_factory.h>
#include <deque>
#include <task/idle_task.h>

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
        // TODO: Consider pushing the tick_tree() method and its contents into the execute method of a task
        // TODO: The execute method should be the method that will be ran after the task has been dequeued
        // This can be combined with the 'TODO' below
        status = current_task->execute();

        Blackboard::Ptr blackboard = current_task->blackboard();
        std::vector<StringView> keys = blackboard->getKeys();

        if (!keys.empty() && blackboard->get<bool>("complete") && isStatusCompleted(status)) {
//        if (isStatusCompleted(status)) {
           // AbstractTask* dequeued_task = priority_scheduler.dequeue();
            current_task = nullptr;
            // std::cout << "Dequeuing task with name " << dequeued_task->name() << std::endl;
        }

        if (!priority_scheduler.is_empty()) {
            status = NodeStatus::IDLE;
        }

        ros::Duration sleep_time(1);
        std::cout << "Sleeping" << std::endl;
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
    IdleTask idle_task(&priority_scheduler, "IdleTask", factory);
    Task task_a("TaskA", Priority::LOW, factory, &priority_scheduler);
    Task task_b("TaskB", Priority::HIGH, factory, &priority_scheduler);

    priority_scheduler.enqueue(&idle_task); //TODO: Create a Tree for the Idle Task which should be just executing the execute method of the IdleTask class
    priority_scheduler.enqueue(&task_a);
    priority_scheduler.enqueue(&task_b);

    ROS_WARN("Name of Tasks: ");
    std::cout << priority_scheduler.size() << std::endl;
    std::cout << "---------------------" << std::endl;
    for(int i = 0; i < priority_scheduler.size(); i++){
        std::cout << priority_scheduler.index(i)->name() << std::endl;
    }
    std::cout << "---------------------" << std::endl;

    run(priority_scheduler);

    ROS_INFO("Tree execution finished.");

    return 0;
}