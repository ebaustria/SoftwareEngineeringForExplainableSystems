#ifndef EXPLAINER_BT_EXPLAIN_CAUSALITY_BEHAVIOR_H
#define EXPLAINER_BT_EXPLAIN_CAUSALITY_BEHAVIOR_H

#include <string>
#include <ros/ros.h>
#include "common_structs.h"
#include <behaviortree_cpp/bt_factory.h>
#include <delivery_bot_explainer_msgs/CausalityExplanation.h>
#include <delivery_bot_explainer_msgs/BehaviorExplanation.h>


using namespace BT;

class ExplainCausalityBehavior : public BT::SyncActionNode {
public:
    ExplainCausalityBehavior(const std::string& name, const BT::NodeConfiguration& config, int& unsearched_t,
                             ros::Publisher& causality_pub, ros::Publisher& behavior_pub):
                             BT::SyncActionNode(name, config), unsearched_tables(unsearched_t),
                             causality_publisher(causality_pub), behavior_publisher(behavior_pub) {}

    BT::NodeStatus tick() override {
        delivery_bot_explainer_msgs::CausalityExplanation causality_msg;
        delivery_bot_explainer_msgs::BehaviorExplanation behavior_msg;

        behavior_msg.unsearched_tables = unsearched_tables;
        behavior_msg.explanation = "xyz";
        causality_msg.photo = "abc";
        causality_msg.reason = "xyz";

        causality_publisher.publish(causality_msg);
        behavior_publisher.publish(behavior_msg);

        std::cout << "ExplainCausalityBehavior succeeded!" << std::endl;
        return NodeStatus::SUCCESS;
    }

    static BT::PortsList providedPorts() {
        return{ };
    }
private:
    int unsearched_tables;
    ros::Publisher behavior_publisher;
    ros::Publisher causality_publisher;
};

#endif //EXPLAINER_BT_EXPLAIN_CAUSALITY_BEHAVIOR_H
