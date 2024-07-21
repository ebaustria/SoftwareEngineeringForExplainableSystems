#include "task/movement_task.h"

MovementTask::MovementTask(PersonSharedPtr assigner, const char* name, uint16_t goal_id, BehaviorTreeFactory* factory) : AbstractTask(assigner, name, factory), _goal_id(goal_id) {
    _tree.initialize();
}
