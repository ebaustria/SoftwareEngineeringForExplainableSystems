#include "task/introduce_task.h"
#include <iostream>

IntroduceTask::IntroduceTask(PriorityScheduler* priority_scheduler, const char* name, BehaviorTreeFactory& factory) : Task(name, Priority::LOW, factory, priority_scheduler) {
}

NodeStatus IntroduceTask::tick_tree() {
    std::cout << "Executing Task: " << this->name() << std::endl;
    return Task::tick_tree();
}
