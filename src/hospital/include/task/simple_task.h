#ifndef SIMPLETASK_H
#define SIMPLETASK_H

#include "task/abstract_task.h"

class SimpleTask : public AbstractTask {

    public:
        SimpleTask(const char* name, Priority initial_priority, BehaviorTreeFactory* factory, PriorityScheduler* priority_scheduler);

        NodeStatus tick_tree() override;

};



#endif //SIMPLETASK_H
