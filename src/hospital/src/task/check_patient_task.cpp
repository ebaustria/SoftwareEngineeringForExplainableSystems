#include "task/check_patient_task.h"


CheckPatientTask::CheckPatientTask(const char* name, CheckPatientConfig& config, PoseSharedPtr& current_pos, ModelsSharedPtr& model_states,
BehaviorTreeFactory* factory) : AbstractTask(name, factory), _config(config), _current_pos(current_pos), _model_states(model_states) {
    _priority = Priority::HIGH;
    set_blackboard_values();
}

// TODO Tick first node before setting blackboard values
NodeStatus CheckPatientTask::tick_tree() {
    return _tree.tickOnce();
}

void CheckPatientTask::set_blackboard_values() {
    Blackboard::Ptr blackboard = this->blackboard();
    std::string patient_name = _config.patient_name;
    geometry_msgs::Point point = _current_pos->pose.position;
    std::string current_pos_str = std::to_string(point.x) + ";" + std::to_string(point.y) + ";" + std::to_string(point.z);

    int loc_ind = NavUtil::find_location_index(_model_states, patient_name);
    std::string goal = NavUtil::derive_position(_model_states, patient_name, loc_ind);
    std::string orientation = NavUtil::orientation_string(patient_name);

    blackboard->set("patient", patient_name);
    blackboard->set("position", current_pos_str);
    blackboard->set("goal", goal);
    blackboard->set("orientation", orientation);
    blackboard->set("request", _config.request);
    std::string state_string = "snacks=" + std::to_string(_config.state.snacks) + ";" + "meds=" + std::to_string(_config.state.meds);
    blackboard->set("state", state_string);
}