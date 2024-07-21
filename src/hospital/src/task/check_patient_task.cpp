#include "task/check_patient_task.h"


CheckPatientTask::CheckPatientTask(PersonSharedPtr assigner, const char* name, uint16_t patient_id, BehaviorTreeFactory* factory) : MovementTask(assigner, name, patient_id, factory) {
    set_blackboard_values();
    _priority = Priority::HIGH;
}

// TODO Tick first node before setting blackboard values
void CheckPatientTask::set_blackboard_values() {
    Blackboard::Ptr blackboard = this->blackboard();
    PatientSharedPtr patient = KnowledgeBase::find_patient(_goal_id);
    PoseSharedPtr robot_pose = KnowledgeBase::robot_pose();
    geometry_msgs::Point point = robot_pose->pose.position;
    std::string current_pos_str = std::to_string(point.x) + ";" + std::to_string(point.y) + ";" + std::to_string(point.z);

    int loc_ind = NavUtil::find_location_index(_goal_id);
    std::string goal = NavUtil::derive_position(_goal_id, loc_ind);
    std::string orientation = NavUtil::orientation_string(_goal_id);

    blackboard->set("patient", patient->id);
    blackboard->set("position", current_pos_str);
    blackboard->set("goal", goal);
    blackboard->set("orientation", orientation);
    blackboard->set("request", patient->patient_request);
    RobotState* state = KnowledgeBase::robot_state();
    std::string state_string = NavUtil::state_string(state);
    blackboard->set("state", state_string);
}