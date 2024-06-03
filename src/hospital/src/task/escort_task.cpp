#include "task/escort_task.h"

EscortTask::EscortTask(const char* name, const std::string& start_loc, const std::string& goal_loc, std::shared_ptr<gazebo_msgs::ModelStates>& model_states,
Priority initial_priority, BehaviorTreeFactory& factory, PriorityScheduler* priority_scheduler)
: Task(name, initial_priority, factory, priority_scheduler), _start_location(start_loc), _goal_location(goal_loc), _model_states(model_states) { }

std::string EscortTask::start_location() {
    return _start_location;
}

std::string EscortTask::goal_location() {
    return _goal_location;
}

void EscortTask::set_blackboard_values() {
    Blackboard::Ptr blackboard = this->blackboard();
    int start_loc_ind = -1;
    int goal_loc_ind = -1;
    int index = 0;

    for (auto name : _model_states->name) {
        if (name == _start_location) {
            start_loc_ind = index;
        }
        if (name == _goal_location) {
            goal_loc_ind = index;
        }
        ++index;
    }

    std::string start_goal = position_string(_model_states->pose[start_loc_ind].position);
    std::string end_goal = position_string(_model_states->pose[goal_loc_ind].position);
    
    blackboard->set("start_goal", start_goal);
    blackboard->set("end_goal", end_goal);
}

NodeStatus EscortTask::tick_tree() {
    set_blackboard_values();
    return _tree.tickOnce();
}
