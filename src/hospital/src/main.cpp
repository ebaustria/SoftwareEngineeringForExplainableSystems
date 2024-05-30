#include <ros/ros.h>
#include <behaviortree_cpp/bt_factory.h>
#include <tf/transform_listener.h>
#include "task/idle_task.h"
#include "task/task.h"
#include "task/escort_task.h"
#include "scheduler/priority.h"
#include "scheduler/priority_scheduler.h"
#include "tree_loader.h"
#include "tree_nodes/some_simple_action_node.h"
#include "tree_nodes/ros_action_node.h"
#include "tree_nodes/move_bot.h"

using namespace BT;

void update_position(tf::TransformListener& listener, tf::StampedTransform& transform) {
    try {
        ros::Time now = ros::Time::now();
        listener.waitForTransform("/map", "/base_footprint", now, ros::Duration(10.0));
        listener.lookupTransform("/map", "/base_footprint", now, transform);
    }
    catch (tf::TransformException ex) {
        ROS_ERROR("%s", ex.what());
        ros::Duration(1.0).sleep();
    }
}

void run(PriorityScheduler& priority_scheduler, tf::TransformListener& listener, tf::StampedTransform& current_transform) {
    NodeStatus status = NodeStatus::IDLE;
    AbstractTask* current_task = nullptr;

    while (ros::ok() && !priority_scheduler.is_empty() && (status == NodeStatus::IDLE || status == NodeStatus::RUNNING)) {
        ros::spinOnce();
        update_position(listener, current_transform);

        // Only set new current task if last task is finished
        if (!current_task) {
            current_task = priority_scheduler.dequeue();
        }
        // TODO: Consider pushing the tick_tree() method and its contents into the execute method of a task
        // TODO: The execute method should be the method that will be ran after the task has been dequeued
        // This can be combined with the 'TODO' below
        status = current_task->tick_tree();

        Blackboard::Ptr blackboard = current_task->blackboard();
        std::vector<StringView> keys = blackboard->getKeys();

        // TODO Figure out if blackboard is needed here
        //if (!keys.empty() && blackboard->get<bool>("complete") && isStatusCompleted(status)) {
        if (isStatusCompleted(status)) {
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
    tf::TransformListener tf_listener;
    tf::StampedTransform current_transform;
    update_position(tf_listener, current_transform);

    /* Behavior tree setup */
	BehaviorTreeFactory factory;
    factory.registerNodeType<SomeSimpleActionNode>("SomeSimpleActionNode");
    RegisterRosAction<MoveBot>(factory, "MoveToGoal", nh);
    factory.registerSimpleCondition("AtStartPoint",
    [&current_transform](TreeNode&){
        if (1) {
            return NodeStatus::SUCCESS;
        }
        return NodeStatus::FAILURE;
    });
    TreeLoader::register_trees(factory);

    /* Priority scheduler setup */
    PriorityScheduler priority_scheduler;
    IdleTask idle_task(&priority_scheduler, "IdleTask", factory);
    EscortTask escort_task("EscortPerson", Priority::MEDIUM, factory, &priority_scheduler, "empty description");
    Task task_a("TaskA", Priority::LOW, factory, &priority_scheduler);
    Task task_b("TaskB", Priority::HIGH, factory, &priority_scheduler);

    priority_scheduler.enqueue(&idle_task); //TODO: Create a Tree for the Idle Task which should be just executing the execute method of the IdleTask class
    priority_scheduler.enqueue(&task_a);
    priority_scheduler.enqueue(&task_b);
    priority_scheduler.enqueue(&escort_task);

    run(priority_scheduler, tf_listener, current_transform);

    ROS_INFO("Tree execution finished.");

    return 0;
}