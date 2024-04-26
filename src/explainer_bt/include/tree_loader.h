#ifndef DELIVERY_BOT_EXPLAINER_TREE_LOADER_H
#define DELIVERY_BOT_EXPLAINER_TREE_LOADER_H

#include "behaviortree_cpp/bt_factory.h"

class TreeLoader {
public:
    static BT::Tree create_tree(BT::BehaviorTreeFactory& factory) {
        // std::string cwd = std::filesystem::current_path();
        std::filesystem::path current_path = __FILE__;
        std::filesystem::path parent_path = current_path.parent_path().parent_path();
        std::string search_directory = parent_path.string() + "/trees";

        using std::filesystem::directory_iterator;

        for (auto const& entry : directory_iterator(search_directory)) {
            if (entry.path().extension() == ".xml") {
                factory.registerBehaviorTreeFromFile(entry.path().string());
            }
        }

        auto tree = factory.createTree("MainTree");

        return tree;
    }
};

#endif //DELIVERY_BOT_EXPLAINER_TREE_LOADER_H
