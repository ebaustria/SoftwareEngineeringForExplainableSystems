#include "task/check_patient_task.h"


CheckPatientTask::CheckPatientTask(const char* name, const std::string& patient_name, PoseSharedPtr& current_pos, ModelsSharedPtr& model_states,
BehaviorTreeFactory* factory) : AbstractTask(name, factory), _patient_name(patient_name), _current_pos(current_pos), _model_states(model_states) {
    _priority = Priority::HIGH;
}


NodeStatus CheckPatientTask::tick_tree() {
    return _tree.tickOnce();
}

void CheckPatientTask::set_blackboard_values() {

}