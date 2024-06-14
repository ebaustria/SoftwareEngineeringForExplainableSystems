#ifndef IDLE_TASK_H
#define IDLE_TASK_H

#include "task/abstract_task.h"


class IdleTask : public AbstractTask {
private:
    static constexpr int _RANDOM_ARRAY_BUFFER_SIZE = 10;
    void _create_random_tasks(const ros::TimerEvent& event);
public:
    IdleTask(const char* name, BehaviorTreeFactory* behavior_tree_factory, PriorityScheduler* priority_scheduler);
    ~IdleTask() override;

    int task_counter = 0;

    AbstractTask* task_gate[_RANDOM_ARRAY_BUFFER_SIZE] = {};
};



#endif //IDLE_TASK_H
