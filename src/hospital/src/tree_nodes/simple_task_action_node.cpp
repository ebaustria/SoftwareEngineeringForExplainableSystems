#include "tree_nodes/simple_task_action_node.h"

SimpleTaskActionNode::SimpleTaskActionNode(const std::string &name, const BT::NodeConfiguration &config)
: BT::SyncActionNode(name, config) {}

BT::NodeStatus SimpleTaskActionNode::tick() {
    Subtask subtask{ name: this->name() };
    KnowledgeBase::set_current_subtask(subtask);
    return BT::NodeStatus::SUCCESS;
}

BT::PortsList SimpleTaskActionNode::providedPorts() {
    return {};
}



