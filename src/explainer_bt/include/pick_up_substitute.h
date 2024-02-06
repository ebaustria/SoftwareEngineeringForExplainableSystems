#ifndef EXPLAINER_BT_PICK_UP_SUBSTITUTE_H
#define EXPLAINER_BT_PICK_UP_SUBSTITUTE_H

#include <string>
#include <behaviortree_cpp/bt_factory.h>
#include <common_structs.h>


using namespace BT;

class PickUpSubstitute : public BT::SyncActionNode {
public:
    PickUpSubstitute(const std::string& name, const BT::NodeConfiguration& config)
            : BT::SyncActionNode(name, config) {}

    BT::NodeStatus tick() override {
        Object object;
        std::vector<Object> contents;
        if (!getInput<Object>("object", object)) {
            return NodeStatus::FAILURE;
        }
        if (!getInput<std::vector<Object>>("contents", contents)) {
            return NodeStatus::FAILURE;
        }

        for (Object obj : contents) {
            if (obj.category == object.category) {
                std::cout << "PickUpSubstitute: " << obj.name << std::endl;
                return NodeStatus::SUCCESS;
            }
        }
        return NodeStatus::FAILURE;
    }

    static BT::PortsList providedPorts() {
        return{ BT::InputPort<std::vector<Object>>("contents"), BT::InputPort<Object>("object") };
    }
};

#endif //EXPLAINER_BT_PICK_UP_SUBSTITUTE_H
