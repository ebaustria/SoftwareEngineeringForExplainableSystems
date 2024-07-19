#include "task/simple_task.h"

SimpleTask::SimpleTask(PersonSharedPtr assigner, const char *name, BehaviorTreeFactory *factory) : AbstractTask(assigner, name, factory) {}

NodeStatus SimpleTask::tick_tree() {
    return AbstractTask::tick_tree();
}


