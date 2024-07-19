#ifndef ESCORT_TASK_H
#define ESCORT_TASK_H

#include <string>

#include "core/tree_node_utils.h"
#include "core/nav_utils.h"
#include "task/movement_task.h"

class EscortTask : public MovementTask {
public:
    EscortTask(PersonSharedPtr assigner, const char* name, int start_id, int goal_id, BehaviorTreeFactory* factory);

    void set_blackboard_values() override;
private:
    int _start_id;
};

#endif //ESCORT_TASK_H
