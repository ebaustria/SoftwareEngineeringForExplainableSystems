#ifndef EXPLAINER_BT_PICK_UP_OBJECT_H
#define EXPLAINER_BT_PICK_UP_OBJECT_H

#include <string>
#include <behaviortree_cpp/bt_factory.h>
#include <common_structs.h>


using namespace BT;

class PickUpObject : public BT::SyncActionNode {
public:
    PickUpObject(const std::string& name, const BT::NodeConfiguration& config)
            : BT::SyncActionNode(name, config) {}

    BT::NodeStatus tick() override {
        Object object;
        std::vector<Object> contents;
        if (!getInput<Object>("object", object)) {
            std::cout << "No object received as input" << std::endl;
            return NodeStatus::FAILURE;
        }
        if (!getInput<std::vector<Object>>("contents", contents)) {
            std::cout << "No contents received as input" << std::endl;
            return NodeStatus::FAILURE;
        }

        for (Object obj : contents) {
            if (obj.name == object.name && obj.category == object.category) {
                std::cout << "PickUpObject: " << object.name << std::endl;
                return NodeStatus::SUCCESS;
            }
        }
        return NodeStatus::FAILURE;
    }

    static BT::PortsList providedPorts() {
        return{ BT::InputPort<std::vector<Object>>("contents"), BT::InputPort<Object>("object") };
    }
};

#endif //EXPLAINER_BT_PICK_UP_OBJECT_H
