#include "core/tree_loader.h"
#include "ros/package.h"

#include <ros/exceptions.h>

void TreeLoader::register_trees(BehaviorTreeFactory& factory) {

    /*
    std::filesystem::path current_path = __FILE__;
    std::filesystem::path parent_path = current_path.parent_path().parent_path();
    std::string search_directory = parent_path.string() + "/trees";
    */

    const std::string trees_path = ros::package::getPath("hospital") + "/trees";

    if(trees_path.empty()) {
        throw ros::InvalidNameException("Couldn't found path: " + trees_path);
    }

    using std::filesystem::directory_iterator;

    for (auto const& entry : directory_iterator(trees_path)) {
        if (entry.path().extension() == ".xml") {
            factory.registerBehaviorTreeFromFile(entry.path().string());
        }
    }
}

 Tree TreeLoader::create_tree(BehaviorTreeFactory& factory, std::string& tree_name) {
    auto tree = factory.createTree(tree_name);
    return tree;
}