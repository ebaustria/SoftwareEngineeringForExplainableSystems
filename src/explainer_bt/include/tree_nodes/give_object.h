#ifndef EXPLAINER_BT_GIVE_OBJECT_H
#define EXPLAINER_BT_GIVE_OBJECT_H

#include <string>
#include "common_structs.h"
#include <behaviortree_cpp/bt_factory.h>


using namespace BT;

class GiveObject : public BT::SyncActionNode {
public:
    GiveObject(const std::string& name, const BT::NodeConfiguration& config, std::shared_ptr<Object>& obj)
            : BT::SyncActionNode(name, config), object(obj) {}

    BT::NodeStatus tick() override {
        if (!object) {
            std::cout << "GiveObject: No object to give!" << std::endl;
            return NodeStatus::FAILURE;
        }

        std::cout << "GiveObject: " << object->name << std::endl;
        setOutput<Object>("object", *object);
        return NodeStatus::SUCCESS;
    }

    static BT::PortsList providedPorts() {
        return{ BT::OutputPort<Object>("object") };
    }
private:
    std::shared_ptr<Object> object;
};

#endif //EXPLAINER_BT_GIVE_OBJECT_H
