#include "scheduler/priority_scheduler.h"

#include <iostream>
#include <task/idle_task.h>

std::priority_queue<AbstractTask*, std::vector<AbstractTask*>, Compare>
    PriorityScheduler::priority_queue() {
    return _queue; // Copy of queue to make _queue readonly from outside
}

void PriorityScheduler::enqueue(AbstractTask* tiago_task) {
    std::lock_guard<std::mutex> lock(_mutex_priority_queue);
    _queue.push(tiago_task);
}

AbstractTask* PriorityScheduler::dequeue() {
    std::lock_guard<std::mutex> lock(_mutex_priority_queue);
    if(_queue.empty()) {
        return nullptr;
    }

    AbstractTask* return_value = _queue.top();
    _queue.pop();
    return return_value;
}

bool PriorityScheduler::is_empty() {
    std::lock_guard<std::mutex> lock(_mutex_priority_queue);
    return _queue.empty();
}

AbstractTask *PriorityScheduler::top() {
    std::lock_guard<std::mutex> lock(_mutex_priority_queue);
    return _queue.top();
}

void PriorityScheduler::run() {
    std::cout << "Beginning to schedule tasks..." << std::endl;

    while (!is_empty()) {
        AbstractTask* current_task = dequeue();
        current_task->execute();
    }

    std::cout << "PANIC: No more tasks in queue, node will stop!";
}

