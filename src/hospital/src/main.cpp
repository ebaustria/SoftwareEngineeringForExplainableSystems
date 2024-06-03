#include <memory>
#include <ros/ros.h>
#include <behaviortree_cpp/bt_factory.h>
#include <tf/transform_listener.h>
#include "nav_utils.h"
#include "task/idle_task.h"
#include "task/task.h"
#include "task/escort_task.h"
#include "scheduler/priority.h"
#include "scheduler/priority_scheduler.h"
#include "tree_loader.h"
#include "tree_nodes/some_simple_action_node.h"
#include "tree_nodes/ros_action_node.h"
#include "tree_nodes/move_bot.h"
#include "gazebo_msgs/ModelStates.h"

using namespace BT;

void update_position(tf::TransformListener& listener, geometry_msgs::PoseStamped& pose_stamped, ros::Publisher& pose_pub) {
    tf::StampedTransform transform;
    try {
        listener.waitForTransform("/map", "/base_footprint", ros::Time(0), ros::Duration(10.0));
        listener.lookupTransform("/map", "/base_footprint", ros::Time(0), transform);
    }
    catch (tf::TransformException ex) {
        ROS_ERROR("%s", ex.what());
        ros::Duration(1.0).sleep();
    }

    pose_stamped.header.stamp = ros::Time::now();
    pose_stamped.header.frame_id = "base_footprint";

    pose_stamped.pose.position.x = transform.getOrigin().x();
    pose_stamped.pose.position.y = transform.getOrigin().y();
    pose_stamped.pose.position.z = transform.getOrigin().z();

    pose_stamped.pose.orientation.x = transform.getRotation().x();
    pose_stamped.pose.orientation.y = transform.getRotation().y();
    pose_stamped.pose.orientation.z = transform.getRotation().z();
    pose_stamped.pose.orientation.w = transform.getRotation().w();

    pose_pub.publish(pose_stamped);
}

void run(PriorityScheduler& priority_scheduler, tf::TransformListener& listener, geometry_msgs::PoseStamped& pose_stamped, ros::Publisher& pose_pub) {
    NodeStatus status = NodeStatus::IDLE;
    AbstractTask* current_task = nullptr;

    while (ros::ok() && !priority_scheduler.is_empty() && (status == NodeStatus::IDLE || status == NodeStatus::RUNNING)) {
        ros::spinOnce();
        update_position(listener, pose_stamped, pose_pub);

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
        }

        if (!priority_scheduler.is_empty()) {
            status = NodeStatus::IDLE;
        }

        ros::Duration sleep_time(1);
        sleep_time.sleep();
    }
}

int main(int argc, char* argv[]) {
    ros::init(argc, argv, "hospital_main");
    ros::NodeHandle nh;
    std::shared_ptr<gazebo_msgs::ModelStates> model_states = std::make_shared<gazebo_msgs::ModelStates>();
    ros::Publisher pose_pub = nh.advertise<geometry_msgs::PoseStamped>("robot_position", 1000);
    ros::Subscriber gazebo_model_sub = nh.subscribe<gazebo_msgs::ModelStates>("gazebo/model_states", 1000, [&model_states](const gazebo_msgs::ModelStates::ConstPtr& msg) {
        *model_states = *msg;
    });
    tf::TransformListener tf_listener;
    geometry_msgs::PoseStamped current_pos;
    update_position(tf_listener, current_pos, pose_pub);

    /* Behavior tree setup */
	BehaviorTreeFactory factory;
    factory.registerNodeType<SomeSimpleActionNode>("SomeSimpleActionNode");
    RegisterRosAction<MoveBot>(factory, "MoveToStart", nh);
    RegisterRosAction<MoveBot>(factory, "MoveToGoal", nh);
    factory.registerSimpleCondition("AtStartPoint",
    [&current_pos](TreeNode&) {
        // TODO Get rid of this
        Position3D start_point{ -6.394, 0.815, 0.0 };
        if (check_goal_reached(current_pos, start_point)) {
            return NodeStatus::SUCCESS;
        }

        return NodeStatus::FAILURE;
    });
    TreeLoader::register_trees(factory);

    /* Priority scheduler setup */
    PriorityScheduler priority_scheduler;
    IdleTask idle_task(&priority_scheduler, "IdleTask", factory);
    EscortTask escort_task("EscortPerson", "OpScrubs_2", "VendingMachine_1", model_states, Priority::MEDIUM, factory, &priority_scheduler);
    Task task_a("TaskA", Priority::LOW, factory, &priority_scheduler);
    Task task_b("TaskB", Priority::HIGH, factory, &priority_scheduler);

    priority_scheduler.enqueue(&idle_task); //TODO: Create a Tree for the Idle Task which should be just executing the execute method of the IdleTask class
    priority_scheduler.enqueue(&task_a);
    priority_scheduler.enqueue(&task_b);
    priority_scheduler.enqueue(&escort_task);

    run(priority_scheduler, tf_listener, current_pos, pose_pub);

    ROS_INFO("Tree execution finished.");

    return 0;
}