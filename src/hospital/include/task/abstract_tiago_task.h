#ifndef TIAGOTASK_H
#define TIAGOTASK_H

#include "scheduler/priority.h"

// forward declaration, this class has to be included in all cpp files where functions
// of PriorityScheduler are needed
class PriorityScheduler;

class AbstractTiagoTask {
    public:
        AbstractTiagoTask(Priority initial_priority, PriorityScheduler* priority_scheduler);

        virtual ~AbstractTiagoTask();

        Priority priority() const { return _priority;}

        PriorityScheduler* priority_scheduler;

        virtual void execute() = 0;


    private:
        Priority _priority;

};


#endif //TIAGOTASK_H
