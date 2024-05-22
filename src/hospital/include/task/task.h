#ifndef TASK_H
#define TASK_H

#include <string>

#include "task/abstract_task.h"
#include "scheduler/priority.h"

class Task : public AbstractTask {
private:
    std::string _description;

public:
    Task(const char* name, Priority initial_priority, BehaviorTreeFactory& factory);
    Task(const char* name, Priority initial_priority, BehaviorTreeFactory& factory, const std::string& description);

    std::string name();
    std::string description();

    void name(std::string name);
    void description(std::string description);

    void execute() override;

};

#endif //TASK_H
