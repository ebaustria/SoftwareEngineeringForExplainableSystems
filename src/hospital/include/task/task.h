#ifndef TASK_H
#define TASK_H

#include <string>

#include "task/abstract_task.h"
#include "scheduler/priority.h"
#include "ros/ros.h";

class Task : public AbstractTask {
private:
    std::string _description;

public:
    Task(const char* name, Priority initial_priority, BehaviorTreeFactory& factory, PriorityScheduler* priority_scheduler);
    Task(const char* name, Priority initial_priority, BehaviorTreeFactory& factory, PriorityScheduler* priority_scheduler, const std::string& description);

    std::string description();
    void description(std::string description);

    NodeStatus execute() override;

};

#endif //TASK_H
