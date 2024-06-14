#include "task/escort_task.h"

EscortTask::EscortTask(const char* name, const std::string& start_loc, const std::string& goal_loc, std::shared_ptr<geometry_msgs::PoseStamped>& current_pos, std::shared_ptr<gazebo_msgs::ModelStates>& model_states,
Priority initial_priority, BehaviorTreeFactory& factory, PriorityScheduler* priority_scheduler)
: Task(name, initial_priority, factory, priority_scheduler), _start_location(start_loc), _goal_location(goal_loc), _current_pos(current_pos), _model_states(model_states) { }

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

    geometry_msgs::Point point = _current_pos->pose.position;

    std::string start_goal;
    std::string end_goal;

    if (start_loc_ind != -1) {
        geometry_msgs::Pose start_pose = _model_states->pose[start_loc_ind];
        start_goal = NavUtil::position_string(_start_location, start_pose.position);
    } else {
        start_goal = NavUtil::position_string(_start_location);
    }
    if (goal_loc_ind != -1) {
        geometry_msgs::Pose end_pose = _model_states->pose[goal_loc_ind];
        end_goal = NavUtil::position_string(_goal_location, end_pose.position);
    } else {
        end_goal = NavUtil::position_string(_goal_location);
    }

    std::string start_orientation = NavUtil::orientation_string(_start_location);
    std::string end_orientation = NavUtil::orientation_string(_goal_location);
    std::string current_pos_str = std::to_string(point.x) + ";" + std::to_string(point.y) + ";" + std::to_string(point.z);
    
    blackboard->set("position", current_pos_str);
    blackboard->set("start_goal", start_goal);
    blackboard->set("end_goal", end_goal);
    blackboard->set("start_orientation", start_orientation);
    blackboard->set("end_orientation", end_orientation);
}

NodeStatus EscortTask::tick_tree() {
    set_blackboard_values();
    return _tree.tickOnce();
}
