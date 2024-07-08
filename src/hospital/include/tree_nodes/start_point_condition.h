#ifndef HOSPITAL_START_POINT_CONDITION_H
#define HOSPITAL_START_POINT_CONDITION_H

#include <string>
#include <core/nav_utils.h>
#include "core/tree_node_utils.h"
#include <behaviortree_cpp/bt_factory.h>


using namespace BT;

class StartPointCondition : public ConditionNode {
public:
    StartPointCondition(const std::string& name, const NodeConfiguration& config);

    NodeStatus tick() override;

    static PortsList providedPorts();
};

#endif //HOSPITAL_START_POINT_CONDITION_H
