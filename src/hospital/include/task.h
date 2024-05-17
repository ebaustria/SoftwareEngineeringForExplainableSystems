#ifndef TASK_H
#define TASK_H

#include "behaviortree_cpp/bt_factory.h"
#include "tree_loader.h"

using namespace BT;

class Task {
public:
    Task(BehaviorTreeFactory& factory, const char* name) {
        tree = factory.createTree(name);
    }

    NodeStatus tick_tree();
    Blackboard::Ptr get_blackboard();
private:
    Tree tree;
};

#endif //TASK_H
