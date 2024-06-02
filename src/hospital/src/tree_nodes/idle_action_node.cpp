#include "tree_nodes/idle_action_node.h"

IdleActionNode::IdleActionNode(const std::string &name, const BT::NodeConfiguration &config) : BT::SyncActionNode(name, config) {

}

BT::NodeStatus IdleActionNode::tick() {
    return BT::NodeStatus::SUCCESS;
}

BT::PortsList IdleActionNode::providedPorts() {
    return {};
}


