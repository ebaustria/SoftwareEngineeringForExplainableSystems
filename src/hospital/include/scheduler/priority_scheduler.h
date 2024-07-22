// Include Guard
#ifndef PRIORITY_SCHEDULER_H
#define PRIORITY_SCHEDULER_H

#include <memory>
#include <mutex>
#include "knowledge_base/kb_types.h"
#include "task/abstract_task.h"

typedef std::shared_ptr<AbstractTask> TaskSharedPtr;

struct Compare {
    bool operator()(const TaskSharedPtr a, const TaskSharedPtr b) const {
        if (a->priority() == b->priority()) {
            return a->queue_time() >= b->queue_time();
        }
        return a->priority() < b->priority();
    }
};

struct HistoryTask {
    HistoryTask(PersonSharedPtr assigner, const std::string& name, const Priority priority, const NodeStatus status) {
        this->name = name;
        this->priority = priority;
        this->status = status;
        this->assigner = assigner;
    }

    std::string name;
    Priority priority;
    NodeStatus status;
    PersonSharedPtr assigner;
};

class PriorityScheduler {
    private:
        std::priority_queue<TaskSharedPtr, std::vector<TaskSharedPtr>, Compare> _queue;

        std::priority_queue<TaskSharedPtr, std::vector<TaskSharedPtr>, Compare> _priority_queue();

        std::mutex _mutex_priority_queue;
        std::mutex _mutex_history;

        std::deque<HistoryTask*> _history;

    public:
        PriorityScheduler() = default;
        PriorityScheduler(const PriorityScheduler&) = delete;
        ~PriorityScheduler();

        /**
        * Returns a copy of the history.
        * The last task executed is the first element in the history deque.
        * @return copy of history
        */
        std::deque<HistoryTask*> history();

        /**
         * Enqueues a new Task into the priority_queue. Thread safe.
         * @param tiago_task a new TiagoTask to enqueue
         */
        void enqueue(TaskSharedPtr tiago_task);

        /**
         * Enqueues a new HistoryTask (pointer) into the history queue. Thread safe.
         * @param history_task pointer to the new history task
         */
        void enqueue_history_task(HistoryTask* history_task);

        /**
         * Dequeues a TiagoTask from the priority_queue. Thread safe.
         * @return top element of the priority_queue, if the priority_queue is not empty
         * @return nullptr otherwise
         */
        TaskSharedPtr dequeue();

        /**
         * Returns a pointer (TaskSharedPtr) to the task at the accessed index
         * @param index the index to access
         * @return TaskSharedPtr, pointer of the task at the accessed index
         * @throws std::out_of_range if the accessed index is greater than the current size of the priority_queue or less than 0
         */
        TaskSharedPtr index(int index);

        TaskSharedPtr top();

        /**
         * Checks if the priority_queue is empty. Thread safe.
         * @return true if priority_queue is empty
         * @return false otherwise
         */
        bool is_empty();

        /**
        * Returns the size of the priority_queue.
        * @return size of priority_queue as int
        */
        int size();
};

#endif //PRIORITY_SCHEDULER_H
