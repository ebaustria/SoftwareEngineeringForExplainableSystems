#include "task/movement_task.h"

MovementTask::MovementTask(Person* assigner, const char* name, uint8_t goal_id, BehaviorTreeFactory* factory) : AbstractTask(assigner, name, factory), _goal_id(goal_id) {
    _tree.initialize();
}
