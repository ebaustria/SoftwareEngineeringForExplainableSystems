#include "task/escort_task.h"

EscortTask::EscortTask(Person* assigner, const char* name, const char* start_loc, const char* goal_loc, BehaviorTreeFactory* factory) : MovementTask(assigner, name, goal_loc, factory),
_start_location(start_loc) {
    set_blackboard_values();
    _priority = Priority::MEDIUM;
}

void EscortTask::set_blackboard_values() {
    Blackboard::Ptr blackboard = this->blackboard();
    auto [ start_ind, goal_ind ] = NavUtil::find_location_indices(_start_location, _goal_name);

    PoseSharedPtr robot_pose = KnowledgeBase::robot_pose();
    geometry_msgs::Point point = robot_pose->pose.position;

    std::string start_goal = NavUtil::derive_position(_start_location, start_ind);
    std::string end_goal = NavUtil::derive_position(_goal_name, goal_ind);

    std::string start_orientation = NavUtil::orientation_string(_start_location);
    std::string end_orientation = NavUtil::orientation_string(_goal_name);
    std::string current_pos_str = std::to_string(point.x) + ";" + std::to_string(point.y) + ";" + std::to_string(point.z);
    
    blackboard->set("position", current_pos_str);
    blackboard->set("start_goal", start_goal);
    blackboard->set("end_goal", end_goal);
    blackboard->set("start_orientation", start_orientation);
    blackboard->set("end_orientation", end_orientation);
}
