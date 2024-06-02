#ifndef IDLE_ACTION_NODE_H
#define IDLE_ACTION_NODE_H
#include <behaviortree_cpp/action_node.h>

class IdleActionNode : public BT::SyncActionNode {
public:
    IdleActionNode(const std::string& name, const BT::NodeConfiguration& config);

    BT::NodeStatus tick() override;

    static BT::PortsList providedPorts();

};

#endif //IDLE_ACTION_NODE_H
