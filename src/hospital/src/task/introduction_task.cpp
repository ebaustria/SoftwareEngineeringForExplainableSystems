#include "task/introduction_task.h"
#include <iostream>

IntroductionTask::IntroductionTask(const char* name, BehaviorTreeFactory& factory, PriorityScheduler* priority_scheduler) : Task(name, Priority::LOW, factory, priority_scheduler) {
}

NodeStatus IntroductionTask::execute() {
    std::cout << "Executing Task: " << this->name() << std::endl;
    return Task::execute();
}
