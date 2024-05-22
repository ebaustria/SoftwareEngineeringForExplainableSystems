#ifndef IDLE_TASK_H
#define IDLE_TASK_H

#include "task/task.h"


class IdleTask : public Task {
private:

public:
    explicit IdleTask(const char* name, BehaviorTreeFactory& factory);

    void execute() override;
};



#endif //IDLE_TASK_H
