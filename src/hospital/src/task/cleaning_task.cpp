#include "task/cleaning_task.h"


CleaningTask::CleaningTask(const char* name, CleanRoomConfig& config, PoseSharedPtr& current_pos, ModelsSharedPtr& model_states,
BehaviorTreeFactory* factory) : AbstractTask(name, factory), _config(config), _current_pos(current_pos), _model_states(model_states) {
    _priority = Priority::MEDIUM;
}

NodeStatus CleaningTask::tick_tree() {
    set_blackboard_values();
    return _tree.tickOnce();
}

void CleaningTask::set_blackboard_values() {
    Blackboard::Ptr blackboard = this->blackboard();
    geometry_msgs::Point point = _current_pos->pose.position;
    std::string current_pos_str = std::to_string(point.x) + ";" + std::to_string(point.y) + ";" + std::to_string(point.z);
    
    int loc_ind = NavUtil::find_location_index(_model_states, _config.room_name);
    std::string goal = NavUtil::derive_position(_model_states, _config.room_name, loc_ind);
    std::string orientation = NavUtil::orientation_string(_config.room_name);

    std::string state_string = NavUtil::state_string(&_config.state);
    blackboard->set("goal", goal);
    blackboard->set("orientation", orientation);
    blackboard->set("position", current_pos_str);
    blackboard->set("is_dirty", _config.is_dirty);
    blackboard->set("state", state_string);
}