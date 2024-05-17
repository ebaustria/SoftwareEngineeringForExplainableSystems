#include "scheduler/priority_scheduler.h"

#include <iostream>
#include <cstdlib>

std::priority_queue<AbstractTiagoTask*, std::vector<AbstractTiagoTask*>, Compare> PriorityScheduler::priority_queue() {
    return _queue; // COPY OF QUEUE, IS THAT RIGHT? CURRENTLY PROBABLY YES ...
}


void PriorityScheduler::enqueue(AbstractTiagoTask* tiago_task) {
    _queue.push(tiago_task);
}

AbstractTiagoTask* PriorityScheduler::dequeue() {
    AbstractTiagoTask* returnValue = _queue.top();
    _queue.pop();
    return returnValue;
}

void PriorityScheduler::schedule() {
    std::cout << "Beginning to schedule tasks..." << std::endl;

    while (!_queue.empty()) {
        AbstractTiagoTask* currentTask = _queue.top();
        _queue.pop();
        currentTask->execute();
    }

    std::cout << "PANIC: No more tasks in queue, node will stop!";
}

