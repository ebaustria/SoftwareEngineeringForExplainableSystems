#include "task/escort_task.h"

EscortTask::EscortTask(const char* name, Priority initial_priority, BehaviorTreeFactory& factory, PriorityScheduler* priority_scheduler, const std::string& description)
: Task(name, initial_priority, factory, priority_scheduler, description) { }
