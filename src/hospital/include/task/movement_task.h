#ifndef MOVEMENT_TASK_H
#define MOVEMENT_TASK_H

#include <string>

#include "core/tree_node_utils.h"
#include "core/nav_utils.h"
#include "task/abstract_task.h"

class MovementTask : public AbstractTask {
public:
    MovementTask(PersonSharedPtr assigner, const char* name, uint16_t goal_id, BehaviorTreeFactory* factory);
protected:
    virtual void set_blackboard_values() = 0;

    uint16_t _goal_id;
};

#endif //MOVEMENT_TASK_H
