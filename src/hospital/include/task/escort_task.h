#ifndef ESCORT_TASK_H
#define ESCORT_TASK_H

#include <string>

#include "core/tree_node_utils.h"
#include "core/nav_utils.h"
#include "task/abstract_task.h"
#include "scheduler/priority.h"

class EscortTask : public AbstractTask {
public:
    EscortTask(const char* name, const std::string& start_loc, const std::string& goal_loc, BehaviorTreeFactory* factory);

    std::string start_location();
    std::string goal_location();

    NodeStatus tick_tree() override;
    void set_blackboard_values();
private:
    std::string _start_location;
    std::string _goal_location;
};

#endif //ESCORT_TASK_H
