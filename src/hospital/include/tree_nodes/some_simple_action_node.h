#ifndef HOSPITAL_SOME_SIMPLE_ACTION_NODE_H
#define HOSPITAL_SOME_SIMPLE_ACTION_NODE_H

#include <string>
#include <behaviortree_cpp/bt_factory.h>


using namespace BT;

class SomeSimpleActionNode : public SyncActionNode {
public:
    SomeSimpleActionNode(const std::string& name, const NodeConfiguration& config)
            : SyncActionNode(name, config) {}

    NodeStatus tick() override {
        bool is_terminal = false;
        if (!getInput<bool>("is_terminal", is_terminal)) {
            std::cout << "is_terminal not received as input" << std::endl;
            return BT::NodeStatus::FAILURE;
        }

        if (is_terminal) {
            setOutput("is_execution_complete", true);
        } else {
            setOutput("is_execution_complete", false);
        }
        return NodeStatus::SUCCESS;
    }

    static PortsList providedPorts() {
        return{ InputPort<bool>("is_terminal"), OutputPort<bool>("is_execution_complete") };
    }
private:
};

#endif //HOSPITAL_SOME_SIMPLE_ACTION_NODE_H
