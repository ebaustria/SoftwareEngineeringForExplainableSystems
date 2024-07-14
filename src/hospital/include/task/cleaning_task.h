#ifndef HOSPITAL_CLEANING_TASK_H
#define HOSPITAL_CLEANING_TASK_H

#include "core/tree_node_utils.h"
#include "core/nav_utils.h"
#include "core/knowledge_base.h"
#include <string>
#include "task/movement_task.h"

class CleaningTask : public MovementTask {
public:
    CleaningTask(Person* assigner, const char* name, const char* room_name, BehaviorTreeFactory* factory);

    void set_blackboard_values() override;
};

#endif //HOSPITAL_CLEANING_TASK_H