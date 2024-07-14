#include "scheduler/priority_scheduler.h"

#include <iostream>

void PriorityScheduler::enqueue(AbstractTask* tiago_task) {
    std::lock_guard<std::mutex> lock(_mutex_priority_queue);
    tiago_task->init_queue_time();
    _queue.push(tiago_task);
    ros::Duration(0.01).sleep();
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

std::deque<HistoryTask*> PriorityScheduler::history() {
    std::lock_guard<std::mutex> lock(_mutex_history);
    return _history;
}

void PriorityScheduler::enqueue_history_task(HistoryTask *history_task) {
    std::lock_guard<std::mutex> lock(_mutex_history);
    _history.push_front(history_task);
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
        throw std::out_of_range("Invalid parameter index: " + std::to_string(index) + ", but actual size of the priority_queue is: " + std::to_string(_queue.size()));
    }

    // lock the original priority_queue
    std::lock_guard<std::mutex> lock(_mutex_priority_queue);

    std::priority_queue<AbstractTask*, std::vector<AbstractTask*>, Compare> copied_priority_queue(_queue);

    for(int i = 0; i < index; i++) {
        copied_priority_queue.pop();
    }

    return copied_priority_queue.top();
}

AbstractTask *PriorityScheduler::top() {
    std::lock_guard<std::mutex> lock(_mutex_priority_queue);
    return _queue.top();
}

PriorityScheduler::~PriorityScheduler() {
    for(HistoryTask* history_task : _history) {
        delete history_task;
        history_task = nullptr;
    }

    _history.clear();
}




