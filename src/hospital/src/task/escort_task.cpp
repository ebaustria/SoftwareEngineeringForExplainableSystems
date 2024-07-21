#include "task/escort_task.h"

EscortTask::EscortTask(PersonSharedPtr assigner, const char* name, uint16_t start_id, uint16_t goal_id, BehaviorTreeFactory* factory) : MovementTask(assigner, name, goal_id, factory),
_start_id(start_id) {
    set_blackboard_values();
    _priority = Priority::MEDIUM;
}

void EscortTask::set_blackboard_values() {
    Blackboard::Ptr blackboard = this->blackboard();
    auto [ start_ind, goal_ind ] = NavUtil::find_location_indices(_start_id, _goal_id);

    PoseSharedPtr robot_pose = KnowledgeBase::robot_pose();
    geometry_msgs::Point point = robot_pose->pose.position;

    std::string start_goal = NavUtil::derive_position(_start_id, start_ind);
    std::string end_goal = NavUtil::derive_position(_goal_id, goal_ind);

    std::string start_orientation = NavUtil::orientation_string(_start_id);
    std::string end_orientation = NavUtil::orientation_string(_goal_id);
    std::string current_pos_str = std::to_string(point.x) + ";" + std::to_string(point.y) + ";" + std::to_string(point.z);
    
    blackboard->set("position", current_pos_str);
    blackboard->set("start_goal", start_goal);
    blackboard->set("end_goal", end_goal);
    blackboard->set("start_orientation", start_orientation);
    blackboard->set("end_orientation", end_orientation);
}
