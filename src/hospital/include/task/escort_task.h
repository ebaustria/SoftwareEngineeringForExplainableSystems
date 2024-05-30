#ifndef ESCORT_TASK_H
#define ESCORT_TASK_H

#include <string>

#include "task/task.h"
#include "scheduler/priority.h"

class EscortTask : public Task {
public:
    EscortTask(const char* name, Priority initial_priority, BehaviorTreeFactory& factory, PriorityScheduler* priority_scheduler, const std::string& description);
};

#endif //ESCORT_TASK_H
