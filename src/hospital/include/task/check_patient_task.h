#ifndef CHECK_PATIENT_TASK_H
#define CHECK_PATIENT_TASK_H

#include "knowledge_base/kb_types.h"
#include "knowledge_base/hospital_state.h"
#include "core/nav_utils.h"
#include "task/movement_task.h"

class CheckPatientTask : public MovementTask {
public:
    CheckPatientTask(PersonSharedPtr assigner, const char* name, uint16_t patient_id, BehaviorTreeFactory* factory);

    void set_blackboard_values() override;
};

#endif //CHECK_PATIENT_TASK_H