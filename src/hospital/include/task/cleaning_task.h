#ifndef HOSPITAL_CLEANING_TASK_H
#define HOSPITAL_CLEANING_TASK_H

#include "core/common_types.h"
#include "core/nav_utils.h"
#include "core/knowledge_base.h"
#include <string>
#include "task/abstract_task.h"

class CleaningTask : public AbstractTask {
public:
    CleaningTask(const char* name, const char* room_name, ModelsSharedPtr& model_states, BehaviorTreeFactory* factory);

    NodeStatus tick_tree() override;
    void set_blackboard_values();
private:
    ModelsSharedPtr _model_states;
    std::string _room_name;
};

#endif //HOSPITAL_CLEANING_TASK_H