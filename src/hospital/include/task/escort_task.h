#ifndef ESCORT_TASK_H
#define ESCORT_TASK_H

#include <string>
#include "gazebo_msgs/ModelStates.h"

#include "core/common_types.h"
#include "core/nav_utils.h"
#include "task/abstract_task.h"
#include "scheduler/priority.h"

class EscortTask : public AbstractTask {
public:
    EscortTask(const char* name, const std::string& start_loc, const std::string& goal_loc, PoseSharedPtr& current_pos, ModelsSharedPtr& model_states,
    BehaviorTreeFactory* factory);

    std::string start_location();
    std::string goal_location();

    NodeStatus tick_tree() override;
    void set_blackboard_values();
private:
    std::string _start_location;
    std::string _goal_location;
    ModelsSharedPtr _model_states;
    PoseSharedPtr _current_pos;
};

#endif //ESCORT_TASK_H
