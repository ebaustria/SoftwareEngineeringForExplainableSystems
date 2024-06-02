// Include Guard
#ifndef PRIORITY_SCHEDULER_H
#define PRIORITY_SCHEDULER_H

#include <mutex>
#include <boost/heap/priority_queue.hpp>
#include "task/abstract_task.h"

struct Compare {
    bool operator()(const AbstractTask* a, const AbstractTask* b) const {
        return  a->priority() < b->priority();
    }
};

struct HistoryTask {
    HistoryTask(const std::string& name, const Priority priority, const NodeStatus status) {
        this->name = name;
        this->priority = priority;
        this->status = status;
    }

    std::string name;
    Priority priority;
    NodeStatus status;
};

class PriorityScheduler {
    private:
        boost::heap::priority_queue<AbstractTask*, boost::heap::compare<Compare>> _queue;

        std::mutex _mutex_priority_queue;
        std::mutex _mutex_history;

        std::deque<HistoryTask> _history;

    public:
        PriorityScheduler() = default;
        PriorityScheduler(const PriorityScheduler&) = delete;

        /**
        * Returns a copy of the history.
        * The last task executed is the first element in the history deque.
        * @return copy of history
        */
        std::deque<HistoryTask> history();

        /**
         * Enqueues a new TiagoTask thread-safe into the priority_queue
         * @param tiago_task a new TiagoTask to enqueue
         */
        void enqueue(AbstractTask* tiago_task);

        /**
         * Dequeues a TiagoTask thread-safe from the priority_queue
         * @return top element of the priority_queue, if the priority_queue is not empty
         * @return nullptr otherwise
         */
        AbstractTask* dequeue();

        AbstractTask* index(int index);

        AbstractTask* top();

        /**
         * Checks if the priority_queue is empty, thread-safe
         * @return true if priority_queue is empty
         * @return false otherwise
         */
        bool is_empty();

        /**
        * Returns the size of the priority_queue.
        * @return size of priority_queue as int
        */
        int size();

        /**
         * Executes the scheduled tasks thread-safe, starts the PriorityScheduler
         */
        void run();

};

#endif //PRIORITY_SCHEDULER_H
