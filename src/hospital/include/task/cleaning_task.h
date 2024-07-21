#ifndef HOSPITAL_CLEANING_TASK_H
#define HOSPITAL_CLEANING_TASK_H

#include "core/tree_node_utils.h"
#include "core/nav_utils.h"
#include "knowledge_base/kb_types.h"
#include <string>
#include "task/movement_task.h"

class CleaningTask : public MovementTask {
public:
    CleaningTask(PersonSharedPtr assigner, const char* name, uint16_t room_id, BehaviorTreeFactory* factory);

    void set_blackboard_values() override;
};

#endif //HOSPITAL_CLEANING_TASK_H