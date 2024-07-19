#ifndef SIMPLETASK_H
#define SIMPLETASK_H

#include "task/abstract_task.h"

class SimpleTask : public AbstractTask {

    public:
        SimpleTask(PersonSharedPtr assigner, const char* name, BehaviorTreeFactory* factory);

        NodeStatus tick_tree() override;

};



#endif //SIMPLETASK_H
