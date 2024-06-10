#ifndef HOSPITAL_TREE_LOADER_H
#define HOSPITAL_TREE_LOADER_H

#include "behaviortree_cpp/bt_factory.h"

using namespace BT;

class TreeLoader {
public:
    static void register_trees(BehaviorTreeFactory& factory);
    static Tree create_tree(BehaviorTreeFactory& factory, std::string& tree_name);
};

#endif //HOSPITAL_TREE_LOADER_H
