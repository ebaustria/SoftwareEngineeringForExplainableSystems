#ifndef CHECK_PATIENT_TASK_H
#define CHECK_PATIENT_TASK_H

#include "core/knowledge_base.h"
#include "core/nav_utils.h"
#include "task/abstract_task.h"

class CheckPatientTask : public AbstractTask {
public:
    CheckPatientTask(const char* name, std::string& patient_name, PoseSharedPtr& current_pos, ModelsSharedPtr& model_states, BehaviorTreeFactory* factory);

    NodeStatus tick_tree() override;
    void set_blackboard_values();
private:
    ModelsSharedPtr _model_states;
    PoseSharedPtr _current_pos;
    std::string _patient_name;
};

#endif //CHECK_PATIENT_TASK_H