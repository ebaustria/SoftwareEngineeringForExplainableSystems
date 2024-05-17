// Include Guard
#ifndef PRIORITY_SCHEDULER_H
#define PRIORITY_SCHEDULER_H

#include <queue>
#include <vector>
#include "task/abstract_tiago_task.h"
#include "task/tiago_task.h"

// TODO: make it thread safe


struct Compare {
    bool operator()(const AbstractTiagoTask* a, const AbstractTiagoTask* b) const {
        return  a->priority() < b->priority();
    }
};

class PriorityScheduler {
    private:
        std::priority_queue<AbstractTiagoTask*, std::vector<AbstractTiagoTask*>, Compare> _queue;

    public:
        PriorityScheduler() = default;

        std::priority_queue<AbstractTiagoTask*, std::vector<AbstractTiagoTask*>, Compare> priority_queue();

        void enqueue(AbstractTiagoTask* tiago_task);

        AbstractTiagoTask* dequeue();

        void schedule();
};

#endif //PRIORITY_SCHEDULER_H
