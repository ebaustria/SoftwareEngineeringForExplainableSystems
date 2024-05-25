#ifndef INTRODUCE_YOURSELF_TASK_H
#define INTRODUCE_YOURSELF_TASK_H

#include "task/tiago_task.h"

class IntroduceTask : public TiagoTask {
public:
    IntroduceTask(PriorityScheduler* priority_scheduler, std::string name);

    void execute() override;
};



#endif //INTRODUCE_YOURSELF_TASK_H
