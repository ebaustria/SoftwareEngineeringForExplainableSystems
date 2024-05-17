#ifndef TIAGOTASK_H
#define TIAGOTASK_H

#include "../scheduler/priority.h"

class AbstractTiagoTask {
    public:
        AbstractTiagoTask(Priority initial_priority);

        virtual ~AbstractTiagoTask();

        Priority priority() const { return _priority;}

        virtual void execute() = 0;


    private:
        Priority _priority;

};


#endif //TIAGOTASK_H
