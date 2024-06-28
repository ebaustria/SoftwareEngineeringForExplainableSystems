#include "task/cleaning_task.h"


CleaningTask::CleaningTask(const char* name, CleanRoomConfig& config, PoseSharedPtr& current_pos,
BehaviorTreeFactory* factory) : AbstractTask(name, factory), _config(config), _current_pos(current_pos) {
    _priority = Priority::MEDIUM;
    set_blackboard_values();
}

NodeStatus CleaningTask::tick_tree() {
    return _tree.tickOnce();
}

void CleaningTask::set_blackboard_values() {

}