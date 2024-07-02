#include "tree_nodes/introduction_action_node.h"

IntroductionActionNode::IntroductionActionNode(const std::string &name, const BT::NodeConfiguration& config) : BT::SyncActionNode(name, config) {}

BT::NodeStatus IntroductionActionNode::tick() {
    Subtask subtask{ name: this->name() };
    KnowledgeBase::set_current_subtask(subtask);
    std::cout << "+--------------------------------+" << std::endl;
    std::cout << _introduction_text << std::endl;
    std::cout << "+--------------------------------+" << std::endl;
    return BT::NodeStatus::SUCCESS;
}

BT::PortsList IntroductionActionNode::providedPorts() {
    return {};
}


