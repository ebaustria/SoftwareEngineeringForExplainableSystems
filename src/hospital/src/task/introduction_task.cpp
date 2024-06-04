#include "task/introduction_task.h"

IntroductionTask::IntroductionTask(const char* name, BehaviorTreeFactory& factory, PriorityScheduler* priority_scheduler) : Task(name, Priority::LOW, factory, priority_scheduler) {
}

NodeStatus IntroductionTask::tick_tree() {
    return Task::tick_tree();
}
