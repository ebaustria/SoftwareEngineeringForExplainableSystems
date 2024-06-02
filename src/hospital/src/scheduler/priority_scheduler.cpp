#include "scheduler/priority_scheduler.h"

#include <iostream>
#include <task/idle_task.h>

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

std::deque<HistoryTask> PriorityScheduler::history() {
    std::lock_guard<std::mutex> lock(_mutex_history);
    return _history;
}

bool PriorityScheduler::is_empty() {
    std::lock_guard<std::mutex> lock(_mutex_priority_queue);
    return _queue.empty();
}

int PriorityScheduler::size() {
    std::lock_guard<std::mutex> lock(_mutex_priority_queue);
    return static_cast<int>(_queue.size());
}

AbstractTask *PriorityScheduler::index(const int index) {
    if(index < 0 || index > _queue.size() - 1) {
        throw std::out_of_range("Invalid parameter index: " + std::to_string(index));
    }

    std::lock_guard<std::mutex> lock(_mutex_priority_queue);

    boost::heap::priority_queue<AbstractTask*, boost::heap::compare<Compare>>::iterator queue_iterator = _queue.begin();
    std::advance(queue_iterator, index);

    AbstractTask* return_value = *queue_iterator;

    return return_value;
}

AbstractTask *PriorityScheduler::top() {
    std::lock_guard<std::mutex> lock(_mutex_priority_queue);
    return _queue.top();
}

void PriorityScheduler::run() {
    std::cout << "Beginning to schedule tasks..." << std::endl;

    while (!is_empty()) {
        AbstractTask* current_task = dequeue();
        NodeStatus status = current_task->execute();
        _history.emplace_front(current_task->name(), current_task->priority(), status);
    }

    std::cout << "PANIC: No more tasks in queue, node will stop!";
}

