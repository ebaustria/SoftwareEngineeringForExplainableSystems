#ifndef ABSTRACT_TASK_H
#define ABSTRACT_TASK_H

#include "scheduler/priority.h"
#include "behaviortree_cpp/bt_factory.h"
#include "ros/ros.h"

using namespace BT;

class PriorityScheduler;

class AbstractTask {
public:
    AbstractTask(const char* name, Priority initial_priority, BehaviorTreeFactory* factory, PriorityScheduler* priority_scheduler);

    virtual ~AbstractTask();

    PriorityScheduler* priority_scheduler;
    BehaviorTreeFactory* behavior_tree_factory;

    [[nodiscard]] Priority priority() const { return _priority; }

    virtual NodeStatus tick_tree();

    std::string name();
    void name(std::string name);

    std::string description();
    void description(std::string description);

    Blackboard::Ptr blackboard();
private:
    Priority _priority;
    std::string _description;

protected:
    Tree _tree;
    std::string _name;
};


#endif //ABSTRACT_TASK_H
