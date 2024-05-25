#ifndef IDLE_TIAGO_TASK_H
#define IDLE_TIAGO_TASK_H

#include "task/tiago_task.h"


class IdleTiagoTask: public TiagoTask {
private:
    static constexpr int _RANDOM_ARRAY_BUFFER_SIZE = 10;
public:
    IdleTiagoTask(PriorityScheduler* priority_scheduler, std::string name);
    ~IdleTiagoTask() override;

    int task_counter = 0;

    TiagoTask* task_gate[_RANDOM_ARRAY_BUFFER_SIZE] = {};

    void execute() override;
};



#endif //IDLE_TIAGO_TASK_H
