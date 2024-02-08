#ifndef EXPLAINER_BT_GIVE_OBJECT_H
#define EXPLAINER_BT_GIVE_OBJECT_H

#include <string>
#include "common_structs.h"
#include <behaviortree_cpp/bt_factory.h>


using namespace BT;

class GiveObject : public BT::SyncActionNode {
public:
    GiveObject(const std::string& name, const BT::NodeConfiguration& config, std::shared_ptr<Object>& obj, Order* oa, Order* ob)
            : BT::SyncActionNode(name, config), object(obj), order_a(oa), order_b(ob) {}

    BT::NodeStatus tick() override {
        std::string person;
        if (!object) {
            std::cout << "GiveObject: No object to give!" << std::endl;
            return NodeStatus::FAILURE;
        }
        if (!getInput<std::string>("person", person)) {
            std::cout << "GiveObject: incorrect input" << std::endl;
            return NodeStatus::FAILURE;
        }

        if (person == order_a->recipient) {
            order_a->delivered = true;
        } else if (person == order_b->recipient) {
            order_b->delivered = true;
        } else {
            std::cout << "GiveObject: incorrect input" << std::endl;
            return NodeStatus::FAILURE;
        }

        std::cout << "GiveObject: " << object->name << std::endl;
        return NodeStatus::SUCCESS;
    }

    static BT::PortsList providedPorts() {
        return{ BT::InputPort<std::string>("person") };
    }
private:
    Order* order_a;
    Order* order_b;
    std::shared_ptr<Object> object;
};

#endif //EXPLAINER_BT_GIVE_OBJECT_H
