#ifndef INITIALIZER_H
#define INITIALIZER_H

#include <memory>
#include "behaviortree_cpp/bt_factory.h"
#include "knowledge_base/kb_types.h"
#include "knowledge_base/knowledge_base.h"
#include "task/check_patient_task.h"
#include "task/introduction_task.h"
#include "task/cleaning_task.h"
#include "task/escort_task.h"
#include "scheduler/priority_scheduler.h"

struct InitializerConfig {
    Scenario scenario;
    PoseSharedPtr robot_pose;
    ModelsSharedPtr models;
    PriorityScheduler* priority_scheduler;
    BehaviorTreeFactory* factory;
};

class Initializer {
public:
    static void init(InitializerConfig config);
};

#endif//INITIALIZER_H