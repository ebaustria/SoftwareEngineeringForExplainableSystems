#ifndef TIAGO_TASK_H
#define TIAGO_TASK_H

#include <string>

#include "task/abstract_tiago_task.h"
#include "scheduler/priority.h"

class TiagoTask : public AbstractTiagoTask {
private:
    std::string _name;
    std::string _description;

public:
    TiagoTask(Priority initial_priority, PriorityScheduler* priority_scheduler, std::string name);
    TiagoTask(Priority initial_priority, PriorityScheduler* priority_scheduler, std::string name, std::string description);

    std::string name();
    std::string desctiption();

    void name(std::string name);
    void description(std::string description);

    void execute() override;

};

#endif //TIAGO_TASK_H
