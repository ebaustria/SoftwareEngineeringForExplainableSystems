#ifndef CHECK_PATIENT_TASK_H
#define CHECK_PATIENT_TASK_H

#include "task/abstract_task.h"
#include "geometry_msgs/PoseStamped.h"
#include "gazebo_msgs/ModelStates.h"

class CheckPatientTask : public AbstractTask {
public:
    CheckPatientTask(const char* name, const std::string& patient_name, std::shared_ptr<geometry_msgs::PoseStamped>& current_pos, std::shared_ptr<gazebo_msgs::ModelStates>& model_states,
    BehaviorTreeFactory* factory);

    NodeStatus tick_tree() override;
    void set_blackboard_values();
private:
    std::string _patient_name;
    std::shared_ptr<gazebo_msgs::ModelStates> _model_states;
    std::shared_ptr<geometry_msgs::PoseStamped> _current_pos;
};

#endif //CHECK_PATIENT_TASK_H