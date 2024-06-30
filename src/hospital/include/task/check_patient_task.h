#ifndef CHECK_PATIENT_TASK_H
#define CHECK_PATIENT_TASK_H

#include "core/knowledge_base.h"
#include "core/nav_utils.h"
#include "task/abstract_task.h"

class CheckPatientTask : public AbstractTask {
public:
    CheckPatientTask(const char* name, const char* patient_name, ModelsSharedPtr& model_states, BehaviorTreeFactory* factory);

    NodeStatus tick_tree() override;
    void set_blackboard_values();
private:
    ModelsSharedPtr _model_states;
    std::string _patient_name;
};

#endif //CHECK_PATIENT_TASK_H