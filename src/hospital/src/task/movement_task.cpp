#include "task/movement_task.h"

MovementTask::MovementTask(Person* assigner, const char* name, const char* goal_name, BehaviorTreeFactory* factory) : AbstractTask(assigner, name, factory), _goal_name(goal_name) {
    _tree.initialize();
}
