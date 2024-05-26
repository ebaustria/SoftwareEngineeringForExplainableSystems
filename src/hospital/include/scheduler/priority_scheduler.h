// Include Guard
#ifndef PRIORITY_SCHEDULER_H
#define PRIORITY_SCHEDULER_H

#include <mutex>
#include <queue>
#include <vector>
#include "task/abstract_task.h"

struct Compare {
    bool operator()(const AbstractTask* a, const AbstractTask* b) const {
        return  a->priority() < b->priority();
    }
};

class PriorityScheduler {
    private:
        std::priority_queue<AbstractTask*, std::vector<AbstractTask*>, Compare> _queue;

        std::mutex _mutex_priority_queue;

    public:
        PriorityScheduler() = default;
        PriorityScheduler(const PriorityScheduler&) = delete;

        /**
         * Returns a copy of the priority_queue
         * @return copy of priority_queue
         */
        std::priority_queue<AbstractTask*, std::vector<AbstractTask*>, Compare> priority_queue();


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

        AbstractTask* top();

        /**
         * Checks if the priority_queue is empty, thread-safe
         * @return true if priority_queue is empty
         * @return false otherwise
         */
        bool is_empty();

        /**
         * Executes the scheduled tasks thread-safe, starts the PriorityScheduler
         */
        void run();

};

#endif //PRIORITY_SCHEDULER_H
