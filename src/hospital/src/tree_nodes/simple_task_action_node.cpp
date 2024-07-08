#include "tree_nodes/simple_task_action_node.h"

SimpleTaskActionNode::SimpleTaskActionNode(const std::string &name, const BT::NodeConfiguration &config)
: BT::SyncActionNode(name, config) {}

BT::NodeStatus SimpleTaskActionNode::tick() {
    KnowledgeBase::set_current_subtask(this);
    return BT::NodeStatus::SUCCESS;
}

BT::PortsList SimpleTaskActionNode::providedPorts() {
    return {};
}



