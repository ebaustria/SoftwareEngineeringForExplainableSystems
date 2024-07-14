#ifndef ESCORT_TASK_H
#define ESCORT_TASK_H

#include <string>

#include "core/tree_node_utils.h"
#include "core/nav_utils.h"
#include "task/movement_task.h"

class EscortTask : public MovementTask {
public:
    EscortTask(Person* assigner, const char* name, const char* start_loc, const char* goal_loc, BehaviorTreeFactory* factory);

    void set_blackboard_values() override;
private:
    std::string _start_location;
};

#endif //ESCORT_TASK_H
