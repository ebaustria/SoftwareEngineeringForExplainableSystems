#ifndef SIMPLEACTIONNODE_H
#define SIMPLEACTIONNODE_H
#include <behaviortree_cpp/action_node.h>
#include "core/knowledge_base.h"


class SimpleTaskActionNode : public BT::SyncActionNode {

public:

	SimpleTaskActionNode(const std::string& name, const BT::NodeConfiguration& config);

    BT::NodeStatus tick() override;

    static BT::PortsList providedPorts();

};



#endif //SIMPLEACTIONNODE_H
