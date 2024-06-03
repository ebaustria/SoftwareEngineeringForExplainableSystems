#ifndef ABSTRACT_TASK_H
#define ABSTRACT_TASK_H

#include "scheduler/priority.h"
#include "behaviortree_cpp/bt_factory.h"

using namespace BT;

class PriorityScheduler;

class AbstractTask {
public:
    AbstractTask(const char* name, Priority initial_priority, BehaviorTreeFactory& factory, PriorityScheduler* priority_scheduler);

    virtual ~AbstractTask();

    [[nodiscard]] Priority priority() const { return _priority; }

    PriorityScheduler* priority_scheduler;

    virtual NodeStatus tick_tree() = 0;

    std::string name();
    void name(std::string name);

    Blackboard::Ptr blackboard();
private:
    Priority _priority;
protected:
    Tree _tree; // TODO: Probably better to put into Task Class?
    std::string _name;
};


#endif //ABSTRACT_TASK_H
