#ifndef CHECK_PATIENT_TASK_H
#define CHECK_PATIENT_TASK_H

#include "core/common_types.h"
#include "task/abstract_task.h"
#include "geometry_msgs/PoseStamped.h"
#include "gazebo_msgs/ModelStates.h"

class CheckPatientTask : public AbstractTask {
public:
    CheckPatientTask(const char* name, const std::string& patient_name, PoseSharedPtr& current_pos, ModelsSharedPtr& model_states,
    BehaviorTreeFactory* factory);

    NodeStatus tick_tree() override;
    void set_blackboard_values();
private:
    std::string _patient_name;
    ModelsSharedPtr _model_states;
    PoseSharedPtr _current_pos;
};

#endif //CHECK_PATIENT_TASK_H