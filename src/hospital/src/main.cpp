#include <memory>
#include <deque>
#include <ros/ros.h>
#include <behaviortree_cpp/bt_factory.h>
#include <server/hospital_server.h>
#include <task/simple_task.h>
#include <tf/transform_listener.h>
#include <tree_nodes/simple_task_action_node.h>

#include "gazebo_msgs/ModelStates.h"
#include "core/nav_utils.h"
#include "core/tree_loader.h"
#include "task/idle_task.h"
#include "task/introduction_task.h"
#include "task/abstract_task.h"
#include "task/escort_task.h"
#include "tree_nodes/idle_action_node.h"
#include "tree_nodes/introduction_action_node.h"
#include "tree_nodes/ros_action_node.h"
#include "tree_nodes/move_bot.h"
#include "tree_nodes/start_point_condition.h"
#include "scheduler/priority.h"
#include "scheduler/priority_scheduler.h"

using namespace BT;

void update_position(tf::TransformListener& listener, std::shared_ptr<geometry_msgs::PoseStamped>& pose_stamped, ros::Publisher& pose_pub) {
    tf::StampedTransform transform;
    try {
        listener.waitForTransform("/map", "/base_footprint", ros::Time(0), ros::Duration(10.0));
        listener.lookupTransform("/map", "/base_footprint", ros::Time(0), transform);
    }
    catch (tf::TransformException ex) {
        ROS_ERROR("%s", ex.what());
        ros::Duration(1.0).sleep();
    }

    pose_stamped->header.stamp = ros::Time::now();
    pose_stamped->header.frame_id = "base_footprint";

    pose_stamped->pose.position.x = transform.getOrigin().x();
    pose_stamped->pose.position.y = transform.getOrigin().y();
    pose_stamped->pose.position.z = transform.getOrigin().z();

    pose_stamped->pose.orientation.x = transform.getRotation().x();
    pose_stamped->pose.orientation.y = transform.getRotation().y();
    pose_stamped->pose.orientation.z = transform.getRotation().z();
    pose_stamped->pose.orientation.w = transform.getRotation().w();

    pose_pub.publish(*pose_stamped);
}

void run(PriorityScheduler& priority_scheduler, tf::TransformListener& listener, std::shared_ptr<geometry_msgs::PoseStamped>& pose_stamped, ros::Publisher& pose_pub, HospitalServer& hospital_server) {
    NodeStatus status = NodeStatus::IDLE;
    AbstractTask* current_task = nullptr;

    while (ros::ok() && (status == NodeStatus::IDLE || status == NodeStatus::RUNNING)) {
        // Only set new current task if last task is finished
        if (!current_task) {
            current_task = priority_scheduler.dequeue();
        }
        status = current_task->tick_tree();

        hospital_server.set_parameters(current_task, &status);
        ros::spinOnce(); // callback needs to be after task definition
        update_position(listener, pose_stamped, pose_pub);

        Blackboard::Ptr blackboard = current_task->blackboard();
        std::vector<StringView> keys = blackboard->getKeys();

        if(isStatusCompleted(status)) {
            HistoryTask* history_task = new HistoryTask(current_task->name(), current_task->priority(), status);
            priority_scheduler.enqueue_history_task(history_task);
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
    std::shared_ptr<geometry_msgs::PoseStamped> current_pos = std::make_shared<geometry_msgs::PoseStamped>();
    ros::Publisher pose_pub = nh.advertise<geometry_msgs::PoseStamped>("robot_position", 1000);
    ros::Subscriber gazebo_model_sub = nh.subscribe<gazebo_msgs::ModelStates>("gazebo/model_states", 1000, [&model_states](const gazebo_msgs::ModelStates::ConstPtr& msg) {
        *model_states = *msg;
    });
    tf::TransformListener tf_listener;
    update_position(tf_listener, current_pos, pose_pub);

    /* Behavior tree setup */
    BehaviorTreeFactory factory;
    factory.registerNodeType<StartPointCondition>("StartPointCondition");
    factory.registerNodeType<IntroductionActionNode>("IntroductionActionNode");
    factory.registerNodeType<IdleActionNode>("IdleActionNode");
    factory.registerNodeType<SimpleTaskActionNode>("SimpleTaskActionNode");
    RegisterRosAction<MoveBot>(factory, "MoveToStart", nh);
    RegisterRosAction<MoveBot>(factory, "MoveToGoal", nh);
    TreeLoader::register_trees(factory);

    /* Priority scheduler setup */
    PriorityScheduler priority_scheduler;
    // TODO Change destination from vending machine to something else
    EscortTask escort_task("EscortPerson", "OpScrubs_2", "VendingMachine_1", current_pos, model_states, Priority::MEDIUM, &factory, &priority_scheduler);
    // IdleTask idle_task("IdleTask", factory, &priority_scheduler);
    SimpleTask task_a("SimpleTask", Priority::LOW, &factory, &priority_scheduler);
    SimpleTask task_b("SimpleTask", Priority::HIGH, &factory, &priority_scheduler);

    IntroductionTask introduction_task("IntroductionTask", &factory, &priority_scheduler);
    // priority_scheduler.enqueue(&idle_task);

    priority_scheduler.enqueue(&task_a);
    priority_scheduler.enqueue(&task_b);
    priority_scheduler.enqueue(&escort_task);
    priority_scheduler.enqueue(&introduction_task);

    NodeStatus node_status = NodeStatus::SUCCESS;

    HistoryTask history_task(task_a.name(), task_a.priority(), NodeStatus::FAILURE);
    priority_scheduler.enqueue_history_task(&history_task);

    // Start Hospital Server
    HospitalServer hospital_server;

    hospital_server.set_parameters(&introduction_task, &node_status);

    //run(priority_scheduler, tf_listener, current_pos, pose_pub, hospital_server);
    ros::spin();

    ROS_WARN("Tree execution finished!");

    return 0;
}