#ifndef HOSPITAL_CLEANING_TASK_H
#define HOSPITAL_CLEANING_TASK_H

#include "core/common_types.h"
#include "core/nav_utils.h"
#include "task/abstract_task.h"

class CleaningTask : public AbstractTask {
public:
    CleaningTask(const char* name, CleanRoomConfig& config, PoseSharedPtr& current_pos, ModelsSharedPtr& model_states, BehaviorTreeFactory* factory);

    NodeStatus tick_tree() override;
    void set_blackboard_values();
private:
    ModelsSharedPtr _model_states;
    PoseSharedPtr _current_pos;
    CleanRoomConfig _config;
};

#endif //HOSPITAL_CLEANING_TASK_H