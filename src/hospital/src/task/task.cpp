#include "task/task.h"

#include <iostream>
#include <utility>

Task::Task(const char* name, Priority initial_priority, BehaviorTreeFactory& factory)
    : AbstractTask(name, initial_priority, factory) {
    std::cout << "Created new Task: " << name << " with initial priority: " << static_cast<int>(initial_priority) << std::endl;
}

Task::Task(const char* name, Priority initial_priority, BehaviorTreeFactory& factory, const std::string& description)
    : Task(name, initial_priority, factory) {
    _description = description;
}

std::string Task::name() {
    return _name;
}

std::string Task::description() {
    return _description;
}

void Task::name(std::string name) {
    _name = std::move(name);
}

void Task::description(std::string description) {
    _description = std::move(description);
}

void Task::execute() {
    std::cout << "Executing Task: " << _name << std::endl;
    if(!_description.empty()) {
        std::cout << _name << " is being described as the following: " << _description << std::endl;
    }
}
