#include "task/task.h"

#include <iostream>
#include <utility>

Task::Task(const char* name, Priority initial_priority, BehaviorTreeFactory& factory, PriorityScheduler* priority_scheduler)
    : AbstractTask(name, initial_priority, factory, priority_scheduler) {
    std::cout << "Created new Task: " << name << " with initial priority: " << static_cast<int>(initial_priority) << std::endl;
}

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
    std::cout << "Executing Task: " << _name << std::endl;
    if(!_description.empty()) {
        std::cout << _name << " has the following description: " << _description << std::endl;
    }

    return _tree.tickOnce();
}
