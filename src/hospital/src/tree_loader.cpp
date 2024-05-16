#include "tree_loader.h"

 void TreeLoader::register_trees(BehaviorTreeFactory& factory) {
     std::filesystem::path current_path = __FILE__;
     std::filesystem::path parent_path = current_path.parent_path().parent_path();
     std::string search_directory = parent_path.string() + "/trees";

     using std::filesystem::directory_iterator;

     for (auto const& entry : directory_iterator(search_directory)) {
         if (entry.path().extension() == ".xml") {
             factory.registerBehaviorTreeFromFile(entry.path().string());
         }
     }
}

 Tree TreeLoader::create_tree(BehaviorTreeFactory& factory, std::string& tree_name) {
    auto tree = factory.createTree(tree_name);
    return tree;
}