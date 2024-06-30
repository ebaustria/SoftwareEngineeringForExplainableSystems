#include "task/check_patient_task.h"


CheckPatientTask::CheckPatientTask(const char* name, const char* patient_name, ModelsSharedPtr& model_states,
BehaviorTreeFactory* factory) : AbstractTask(name, factory), _patient_name(patient_name), _model_states(model_states) {
    _priority = Priority::HIGH;
}

// TODO Tick first node before setting blackboard values
NodeStatus CheckPatientTask::tick_tree() {
    set_blackboard_values();
    return _tree.tickOnce();
}

void CheckPatientTask::set_blackboard_values() {
    Blackboard::Ptr blackboard = this->blackboard();
    Patient* patient = KnowledgeBase::find_patient(_patient_name);
    PoseSharedPtr robot_pose = KnowledgeBase::robot_pose();
    geometry_msgs::Point point = robot_pose->pose.position;
    std::string current_pos_str = std::to_string(point.x) + ";" + std::to_string(point.y) + ";" + std::to_string(point.z);

    int loc_ind = NavUtil::find_location_index(_model_states, _patient_name);
    std::string goal = NavUtil::derive_position(_model_states, _patient_name, loc_ind);
    std::string orientation = NavUtil::orientation_string(_patient_name);

    blackboard->set("patient", _patient_name);
    blackboard->set("position", current_pos_str);
    blackboard->set("goal", goal);
    blackboard->set("orientation", orientation);
    blackboard->set("request", patient->patient_request);
    RobotState* state = KnowledgeBase::robot_state();
    std::string state_string = NavUtil::state_string(state);
    blackboard->set("state", state_string);
}