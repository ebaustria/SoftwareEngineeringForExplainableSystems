#ifndef ESCORT_TASK_H
#define ESCORT_TASK_H

#include <string>

#include "core/tree_node_utils.h"
#include "core/nav_utils.h"
#include "task/movement_task.h"

class EscortTask : public MovementTask {
public:
    EscortTask(Person* assigner, const char* name, uint8_t start_id, uint8_t goal_id, BehaviorTreeFactory* factory);

    void set_blackboard_values() override;
private:
    uint8_t _start_id;
};

#endif //ESCORT_TASK_H
