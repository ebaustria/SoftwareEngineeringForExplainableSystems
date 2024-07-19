#ifndef INTRODUCE_TASK_H
#define INTRODUCE_TASK_H

#include "task/abstract_task.h"

class IntroductionTask : public AbstractTask {
public:
    IntroductionTask(PersonSharedPtr assigner, const char* name, BehaviorTreeFactory* factory);

    NodeStatus tick_tree() override;
};



#endif //INTRODUCE_TASK_H
