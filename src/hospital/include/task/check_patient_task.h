#ifndef CHECK_PATIENT_TASK_H
#define CHECK_PATIENT_TASK_H

#include "core/knowledge_base.h"
#include "core/nav_utils.h"
#include "task/movement_task.h"

class CheckPatientTask : public MovementTask {
public:
    CheckPatientTask(Person* assigner, const char* name, uint8_t patient_id, BehaviorTreeFactory* factory);

    void set_blackboard_values() override;
};

#endif //CHECK_PATIENT_TASK_H