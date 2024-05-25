#include "task/tiago_task.h"

#include <iostream>

TiagoTask::TiagoTask(const Priority initial_priority, PriorityScheduler* priority_scheduler, const std::string name) : AbstractTiagoTask(initial_priority, priority_scheduler) {
    this->name(name);
    std::cout << "Created new Task: " << name << " with initial priority: " << static_cast<int>(initial_priority) << std::endl;
}

TiagoTask::TiagoTask(const Priority initial_priority, PriorityScheduler* priority_scheduler, const std::string name, const std::string description) : TiagoTask(initial_priority, priority_scheduler, name) {
    this->description(description);
}

std::string TiagoTask::name() {
    return _name;
}

std::string TiagoTask::desctiption() {
    return _description;
}

void TiagoTask::name(std::string name) {
    _name = name;
}

void TiagoTask::description(std::string description) {
    _description = description;
}

void TiagoTask::execute() {
    std::cout << "Executing Task: " << _name << std::endl;
    if(!_description.empty()) {
        std::cout << _name << " is being described as the following: " << _description << std::endl;
    }
}
