#include "task/movement_task.h"

MovementTask::MovementTask(const char* name, const char* goal_name, BehaviorTreeFactory* factory) : AbstractTask(name, factory), _goal_name(goal_name) {
    _tree.initialize();
}
