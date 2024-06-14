#include "task/simple_task.h"

SimpleTask::SimpleTask(const char *name, Priority initial_priority, BehaviorTreeFactory *factory, PriorityScheduler *priority_scheduler)
: AbstractTask(name, initial_priority, factory, priority_scheduler) {}

NodeStatus SimpleTask::tick_tree() {
    return AbstractTask::tick_tree();
}


