#include "scheduler/priority_scheduler.h"

#include <iostream>

std::priority_queue<AbstractTiagoTask*, std::vector<AbstractTiagoTask*>, Compare>
    PriorityScheduler::priority_queue() {
    return _queue; // Copy of queue to make _queue readonly from outside
}

void PriorityScheduler::enqueue(AbstractTiagoTask* tiago_task) {
    std::lock_guard<std::mutex> lock(_mutex_priority_queue);
    _queue.push(tiago_task);
}

AbstractTiagoTask* PriorityScheduler::dequeue() {
    std::lock_guard<std::mutex> lock(_mutex_priority_queue);
    if(_queue.empty()) {
        return nullptr;
    }

    AbstractTiagoTask* return_value = _queue.top();
    _queue.pop();
    return return_value;
}

bool PriorityScheduler::is_empty() {
    std::lock_guard<std::mutex> lock(_mutex_priority_queue);
    return _queue.empty();
}


void PriorityScheduler::run() {
    std::cout << "Beginning to schedule tasks..." << std::endl;
    std::unique_lock<std::mutex> unique_lock(_mutex_priority_queue);

    while (!is_empty()) {
        AbstractTiagoTask* current_task = dequeue();
        current_task->execute();
    }

    std::cout << "PANIC: No more tasks in queue, node will stop!";
}

