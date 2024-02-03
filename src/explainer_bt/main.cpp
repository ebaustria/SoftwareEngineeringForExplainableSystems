#include "behaviortree_cpp/bt_factory.h"
#include "world_state.h"

using namespace BT;

NodeStatus go_to_table(const WorldState& state) {
    return NodeStatus::SUCCESS;
}

NodeStatus scan_contents(const WorldState& state) {
    return NodeStatus::SUCCESS;
}

NodeStatus pick_up_object(const WorldState& state) {
    return NodeStatus::SUCCESS;
}

NodeStatus pick_up_substitute(const WorldState& state) {
    return NodeStatus::SUCCESS;
}

NodeStatus check_object_found(const WorldState& state) {
    if (state.get_is_carrying_object()) {
        return NodeStatus::SUCCESS;
    }

    return NodeStatus::FAILURE;
}

NodeStatus check_unsearched_tables(const WorldState& state) {
    if (state.get_unsearched_tables() > 0) {
        return NodeStatus::SUCCESS;
    }

    return NodeStatus::FAILURE;
}

int main() {
    BehaviorTreeFactory factory;
    WorldState world_state;
    factory.registerSimpleAction("GoToTable", std::bind(go_to_table, world_state));
    factory.registerSimpleAction("ScanContents", std::bind(scan_contents, world_state));
    factory.registerSimpleAction("PickUpObject", std::bind(pick_up_object, world_state));
    factory.registerSimpleAction("PickUpSubstitute", std::bind(pick_up_substitute, world_state));
    factory.registerSimpleCondition("CheckUnsearchedTables", std::bind(check_unsearched_tables, world_state));
    factory.registerSimpleCondition("CheckObjectFound", std::bind(check_object_found, world_state));
    std::string search_directory = "./";

    using std::filesystem::directory_iterator;

    for (auto const& entry : directory_iterator(search_directory)) {
        if (entry.path().extension() == ".xml") {
            factory.registerBehaviorTreeFromFile(entry.path().string());
        }
    }

    auto tree = factory.createTreeFromFile("behavior_tree.xml");

    tree.tickWhileRunning();

    return 0;
}
