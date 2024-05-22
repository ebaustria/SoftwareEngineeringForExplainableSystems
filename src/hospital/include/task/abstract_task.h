#ifndef ABSTRACT_TASK_H
#define ABSTRACT_TASK_H

#include "scheduler/priority.h"
#include "behaviortree_cpp/bt_factory.h"
#include "tree_loader.h"

using namespace BT;

class AbstractTask {
public:
    AbstractTask(const char* name, Priority initial_priority, BehaviorTreeFactory& factory);

    virtual ~AbstractTask();

    [[nodiscard]] Priority priority() const { return _priority;}

    virtual void execute() = 0;

    std::string name();
    void name(std::string name);

    NodeStatus tick_tree();
    Blackboard::Ptr get_blackboard();
private:
    Priority _priority;
    Tree _tree;
protected:
    std::string _name;
};


#endif //ABSTRACT_TASK_H
