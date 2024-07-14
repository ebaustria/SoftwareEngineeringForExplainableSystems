#ifndef MOVEMENT_TASK_H
#define MOVEMENT_TASK_H

#include <string>

#include "core/tree_node_utils.h"
#include "core/nav_utils.h"
#include "task/abstract_task.h"
#include "scheduler/priority.h"

class MovementTask : public AbstractTask {
public:
    MovementTask(Person* assigner, const char* name, const char* goal_name, BehaviorTreeFactory* factory);
protected:
    virtual void set_blackboard_values() = 0;

    std::string _goal_name;
};

#endif //MOVEMENT_TASK_H
