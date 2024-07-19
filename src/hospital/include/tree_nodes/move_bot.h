#ifndef HOSPITAL_MOVE_BOT_H
#define HOSPITAL_MOVE_BOT_H

#include "tree_nodes/ros_action_node.h"
#include "knowledge_base/knowledge_base.h"
#include "core/tree_node_utils.h"
#include <hospital_msgs/MoveRobotAction.h>
#include "core/nav_utils.h"

using namespace BT;

class MoveBot: public RosActionNode<hospital_msgs::MoveRobotAction> {
public:
    MoveBot(ros::NodeHandle& handle, const std::string& name, const NodeConfiguration & conf);

    static PortsList providedPorts();

    bool sendGoal(GoalType& goal) override;

    NodeStatus onResult(const ResultType& res) override;
    NodeStatus onFailedRequest(FailureCause failure) override;

    void halt() override;
};

#endif //HOSPITAL_MOVE_BOT_H
