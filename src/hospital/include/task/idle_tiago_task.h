#ifndef IDLE_TIAGO_TASK_H
#define IDLE_TIAGO_TASK_H

#include "task/tiago_task.h"


class IdleTiagoTask : public TiagoTask {
private:

public:
    IdleTiagoTask(std::string name);

    void execute() override;
};



#endif //IDLE_TIAGO_TASK_H
