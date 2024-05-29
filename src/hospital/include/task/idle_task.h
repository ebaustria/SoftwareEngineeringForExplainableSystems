#ifndef IDLE_TASK_H
#define IDLE_TASK_H

#include "task/task.h"


class IdleTask : public Task {
private:
    static constexpr int _RANDOM_ARRAY_BUFFER_SIZE = 10;
public:
    IdleTask(PriorityScheduler* priority_scheduler, const char* name, BehaviorTreeFactory& behavior_tree_factory);
    ~IdleTask() override;

    int task_counter = 0;

    Task* task_gate[_RANDOM_ARRAY_BUFFER_SIZE] = {};

    NodeStatus tick_tree() override;
};



#endif //IDLE_TASK_H
