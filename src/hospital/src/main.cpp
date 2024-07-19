#include <memory>
#include <deque>
#include <ros/ros.h>
#include <behaviortree_cpp/bt_factory.h>
#include <raw_explanation_server.h>
#include <task/simple_task.h>
#include <tf/transform_listener.h>
#include <tree_nodes/simple_task_action_node.h>

#include "hospital_msgs/GetExplainee.h"
#include "gazebo_msgs/ModelStates.h"
#include "core/nav_utils.h"
#include "core/tree_loader.h"
#include "task/introduction_task.h"
#include "task/abstract_task.h"
#include "task/escort_task.h"
#include "task/check_patient_task.h"
#include "task/cleaning_task.h"
#include "tree_nodes/idle_action_node.h"
#include "tree_nodes/introduction_action_node.h"
#include "tree_nodes/ros_action_node.h"
#include "tree_nodes/move_bot.h"
#include "tree_nodes/start_point_condition.h"
#include "tree_nodes/handle_patient_request.h"
#include "tree_nodes/check_patient_registration.h"
#include "tree_nodes/clean_room.h"
#include "scheduler/priority.h"
#include "scheduler/priority_scheduler.h"
#include "core/knowledge_base.h"

using namespace BT;

void update_position(tf::TransformListener& listener, PoseSharedPtr& pose_stamped, ros::Publisher& pose_pub) {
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

void run(PriorityScheduler& priority_scheduler, tf::TransformListener& listener, PoseSharedPtr& pose_stamped, ros::Publisher& pose_pub) {
    NodeStatus status = NodeStatus::IDLE;
    AbstractTask* current_task = nullptr;

    while (ros::ok() && (status == NodeStatus::IDLE || status == NodeStatus::RUNNING)) {
        ros::spinOnce();
        update_position(listener, pose_stamped, pose_pub);

        // Only set new current task if last task is finished
        if (!current_task) {
            current_task = priority_scheduler.dequeue();
        }
        status = current_task->tick_tree();

        Blackboard::Ptr blackboard = current_task->blackboard();
        std::vector<StringView> keys = blackboard->getKeys();

        if(isStatusCompleted(status)) {
            HistoryTask* history_task = new HistoryTask(current_task->assigner(), current_task->name(), current_task->priority(), status);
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

void initialize_knowledge_base(ros::NodeHandle& node_handle, PoseSharedPtr current_pos, ModelsSharedPtr models) {
    std::string scenario;
    node_handle.getParam("scenario", scenario);

    if (scenario == "scenario_a") {
        KnowledgeBase::init_scenario_a(current_pos, models);
        return;
    }
    if (scenario == "scenario_b") {
        KnowledgeBase::init_scenario_b();
    }
}

bool get_explainee_callback(hospital_msgs::GetExplainee::Request& req, hospital_msgs::GetExplainee::Response& res) {
    PersonSharedPtr person = KnowledgeBase::find_person(req.uid);
    res.explainee.id = person->id;
    res.explainee.role = person->role;
    return true;
}

int main(int argc, char* argv[]) {
    ros::init(argc, argv, "hospital_main");
    ros::NodeHandle nh;
    ModelsSharedPtr model_states = ros::topic::waitForMessage<gazebo_msgs::ModelStates>("gazebo/model_states", nh);
    PoseSharedPtr current_pos = std::make_shared<geometry_msgs::PoseStamped>();
    ros::Publisher pose_pub = nh.advertise<geometry_msgs::PoseStamped>("robot_position", 1000);
    ros::Subscriber gazebo_model_sub = nh.subscribe<gazebo_msgs::ModelStates>("gazebo/model_states", 1000, [&model_states](const gazebo_msgs::ModelStates::ConstPtr& msg) {
        model_states = std::move(msg);
    });
    ros::ServiceServer explainee_server = nh.advertiseService("get_explainee_service", get_explainee_callback);
    tf::TransformListener tf_listener;
    update_position(tf_listener, current_pos, pose_pub);
    initialize_knowledge_base(nh, current_pos, model_states);

    /* Behavior tree setup */
    BehaviorTreeFactory factory;
    factory.registerNodeType<StartPointCondition>("StartPointCondition");
    factory.registerNodeType<IntroductionActionNode>("IntroductionActionNode");
    factory.registerNodeType<IdleActionNode>("IdleActionNode");
    factory.registerNodeType<SimpleTaskActionNode>("SimpleTaskActionNode");
    factory.registerNodeType<CheckPatientRegistration>("CheckPatientRegistration");
    factory.registerNodeType<HandlePatientRequest>("HandlePatientRequest");
    factory.registerNodeType<CleanRoom>("CleanRoom");
    RegisterRosAction<MoveBot>(factory, "MoveToStart", nh);
    RegisterRosAction<MoveBot>(factory, "MoveToGoal", nh);
    RegisterRosAction<MoveBot>(factory, "MoveToPatient", nh);
    RegisterRosAction<MoveBot>(factory, "MoveToRoom", nh);
    TreeLoader::register_trees(factory);

    /* Priority scheduler setup */
    PriorityScheduler priority_scheduler;
    // EscortTask escort_task_2("EscortPerson", "ElderMalePatient_1", "Toilet_5", current_pos, model_states, &factory);
    // EscortTask escort_task_3("EscortPerson", "ElderMalePatient_2", "Toilet_4", current_pos, model_states, &factory);
    // EscortTask escort_task_4("EscortPerson", "ElderLadyPatient_1", "Toilet_4", current_pos, model_states, &factory);

    std::string visitor_on_phone = "MaleVisitorOnPhone_1";
    EscortTask escort_task_1(KnowledgeBase::find_person(20), "EscortPerson", 20, 6, &factory);
    CheckPatientTask check_patient_task(KnowledgeBase::find_person(12), "CheckPatient", 21, &factory);
    CleaningTask cleaning_task_1(KnowledgeBase::find_person(12), "CleanRoom", 29, &factory);
    CleaningTask cleaning_task_2(KnowledgeBase::find_person(12), "CleanRoom", 27, &factory);
    CleaningTask cleaning_task_3(KnowledgeBase::find_person(12), "CleanRoom", 26, &factory);
    IntroductionTask introduction_task(KnowledgeBase::find_person(13), "IntroductionTask", &factory);

    // priority_scheduler.enqueue(&introduction_task);
    // priority_scheduler.enqueue(&escort_task_1);
    priority_scheduler.enqueue(&cleaning_task_1);
    priority_scheduler.enqueue(&cleaning_task_3);
    priority_scheduler.enqueue(&cleaning_task_2);
    priority_scheduler.enqueue(&check_patient_task);
    // priority_scheduler.enqueue(&escort_task_2);
    // priority_scheduler.enqueue(&escort_task_3);
    // priority_scheduler.enqueue(&escort_task_4);

    RawExplanationServer raw_explanation_server(&priority_scheduler);

    run(priority_scheduler, tf_listener, current_pos, pose_pub);

    ROS_WARN("Tree execution finished!");

    return 0;
}