#ifndef INTRODUCE_TASK_H
#define INTRODUCE_TASK_H

#include "task/task.h"

class IntroduceTask : public Task {
public:
    IntroduceTask(PriorityScheduler* priority_scheduler, const char* name, BehaviorTreeFactory& factory);

    NodeStatus tick_tree() override;
};



#endif //INTRODUCE_TASK_H
