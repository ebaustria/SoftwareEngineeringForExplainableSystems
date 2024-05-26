#include "task/introduce_task.h"
#include <iostream>

IntroduceTask::IntroduceTask(PriorityScheduler* priority_scheduler, const char* name, BehaviorTreeFactory& factory) : Task(name, Priority::LOW, factory, priority_scheduler) {
}

NodeStatus IntroduceTask::execute() {
    std::cout << "Executing Task: " << this->name() << std::endl;
    return Task::execute();
}
