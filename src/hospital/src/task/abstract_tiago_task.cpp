#include "task/abstract_tiago_task.h"

AbstractTiagoTask::AbstractTiagoTask(const Priority initial_priority, PriorityScheduler* priority_scheduler) {
    _priority = initial_priority;
    this->priority_scheduler = priority_scheduler;
}

AbstractTiagoTask::~AbstractTiagoTask() = default;




