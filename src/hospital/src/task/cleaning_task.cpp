#include "task/cleaning_task.h"


CleaningTask::CleaningTask(PersonSharedPtr assigner, const char* name, uint16_t room_id, BehaviorTreeFactory* factory) : MovementTask(assigner, name, room_id, factory) {
    set_blackboard_values();
    _priority = Priority::MEDIUM;
}

void CleaningTask::set_blackboard_values() {
    Blackboard::Ptr blackboard = this->blackboard();
    RoomSharedPtr room = KnowledgeBase::find_room(_goal_id);
    PoseSharedPtr robot_pose = KnowledgeBase::robot_pose();
    geometry_msgs::Point point = robot_pose->pose.position;
    std::string current_pos_str = std::to_string(point.x) + ";" + std::to_string(point.y) + ";" + std::to_string(point.z);
    int loc_ind = NavUtil::find_location_index(_goal_id);
    std::string goal = NavUtil::derive_position(_goal_id, loc_ind);
    std::string orientation = NavUtil::orientation_string(_goal_id);
    RobotState* state = KnowledgeBase::robot_state();
    std::string state_string = NavUtil::state_string(state);
    blackboard->set("contamination_level", room->contamination_level);
    blackboard->set("goal", goal);
    blackboard->set("orientation", orientation);
    blackboard->set("position", current_pos_str);
    blackboard->set("room", _goal_id);
    blackboard->set("state", state_string);
}