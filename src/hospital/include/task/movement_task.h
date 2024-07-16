#ifndef MOVEMENT_TASK_H
#define MOVEMENT_TASK_H

#include <string>

#include "core/tree_node_utils.h"
#include "core/nav_utils.h"
#include "task/abstract_task.h"
#include "scheduler/priority.h"

class MovementTask : public AbstractTask {
public:
    MovementTask(Person* assigner, const char* name, uint8_t goal_id, BehaviorTreeFactory* factory);
protected:
    virtual void set_blackboard_values() = 0;

    uint8_t _goal_id;
};

#endif //MOVEMENT_TASK_H
