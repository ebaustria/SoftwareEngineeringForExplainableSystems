#ifndef INTRODUCTION_ACTION_NODE_H
#define INTRODUCTION_ACTION_NODE_H
#include <behaviortree_cpp/action_node.h>
#include "knowledge_base/knowledge_base.h"

class IntroductionActionNode : public BT::SyncActionNode {
public:
    IntroductionActionNode(const std::string& name, const BT::NodeConfiguration& config);

    BT::NodeStatus tick() override;

    static BT::PortsList providedPorts();

private:
    const std::string _introduction_text =
            "Hello, I'm Tiago, an automated assistant here to support patients and medical staff.\n"
            "I monitor patients, manage medications, facilitate communication and respect everyone's privacy and dignity.\n"
            "If you have any questions or need assistance, feel free to ask me or the supervisor.\n";

};

#endif //INTRODUCTION_ACTION_NODE_H
