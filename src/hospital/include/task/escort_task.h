#ifndef ESCORT_TASK_H
#define ESCORT_TASK_H

#include <string>
#include "gazebo_msgs/ModelStates.h"

#include "core/common_structs.h"
#include "core/nav_utils.h"
#include "task/abstract_task.h"
#include "scheduler/priority.h"

class EscortTask : public AbstractTask {
public:
    EscortTask(const char* name, const std::string& start_loc, const std::string& goal_loc, std::shared_ptr<geometry_msgs::PoseStamped>& current_pos, std::shared_ptr<gazebo_msgs::ModelStates>& model_states,
    Priority initial_priority, BehaviorTreeFactory* factory, PriorityScheduler* priority_scheduler);

    std::string start_location();
    std::string goal_location();

    NodeStatus tick_tree() override;
    void set_blackboard_values();
private:
    std::string _start_location;
    std::string _goal_location;
    std::shared_ptr<gazebo_msgs::ModelStates> _model_states;
    std::shared_ptr<geometry_msgs::PoseStamped> _current_pos;
};

#endif //ESCORT_TASK_H
