#include "task/simple_task.h"

SimpleTask::SimpleTask(const char *name, BehaviorTreeFactory *factory) : AbstractTask(name, factory) {}

NodeStatus SimpleTask::tick_tree() {
    return AbstractTask::tick_tree();
}


