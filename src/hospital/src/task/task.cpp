#include "task/task.h"

#include <iostream>
#include <utility>

Task::Task(const char* name, Priority initial_priority, BehaviorTreeFactory& factory, PriorityScheduler* priority_scheduler)
    : AbstractTask(name, initial_priority, factory, priority_scheduler) {}

Task::Task(const char* name, Priority initial_priority, BehaviorTreeFactory& factory, PriorityScheduler* priority_scheduler, const std::string& description)
    : Task(name, initial_priority, factory, priority_scheduler) {
    _description = description;
}

std::string Task::description() {
    return _description;
}

void Task::description(std::string description) {
    _description = std::move(description);
}

NodeStatus Task::tick_tree() {
    ROS_INFO("Executing Task: %s", this->name().c_str());
    return _tree.tickOnce();
}
