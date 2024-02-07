#ifndef EXPLAINER_BT_EXPLAIN_CONTRAST_H
#define EXPLAINER_BT_EXPLAIN_CONTRAST_H

#include <string>
#include <ros/ros.h>
#include "common_structs.h"
#include <behaviortree_cpp/bt_factory.h>
#include <delivery_bot_explainer_msgs/ContrastExplanation.h>


using namespace BT;

class ExplainContrast : public BT::SyncActionNode {
public:
    ExplainContrast(const std::string& name, const BT::NodeConfiguration& config, Object& ordered_obj,
                    std::shared_ptr<Object>& delivered_obj, ros::Publisher& pub): BT::SyncActionNode(name, config),
                    ordered_object(ordered_obj), delivered_object(delivered_obj), publisher(pub) {}

    BT::NodeStatus tick() override {
        delivery_bot_explainer_msgs::Object ordered_obj_msg;
        delivery_bot_explainer_msgs::Object delivered_obj_msg;
        delivery_bot_explainer_msgs::ContrastExplanation contrast_msg;

        ordered_obj_msg.name = ordered_object.name;
        ordered_obj_msg.category = ordered_object.category;
        delivered_obj_msg.name = delivered_object->name;
        delivered_obj_msg.category = delivered_object->category;
        contrast_msg.ordered_object = ordered_obj_msg;
        contrast_msg.delivered_object = delivered_obj_msg;
        contrast_msg.photo = "abc";
        contrast_msg.reason = "Item \"" + ordered_object.name + "\" could not be located. Item \""
                + delivered_object->name + "\" was delivered instead because \"" + ordered_object.name + "\" and \""
                + delivered_object->name + "\" both have category \""
                + category_to_str(ordered_object.category) + "\".";

        publisher.publish(contrast_msg);



        std::cout << "ExplainContrast succeeded!" << std::endl;
        return NodeStatus::SUCCESS;
    }

    static std::string category_to_str(ObjCategory category) {
        if (category == ObjCategory::SNACK) {
            return "snack";
        }
        if (category == ObjCategory::BEVERAGE) {
            return "beverage";
        }
        return "other";
    }

    static BT::PortsList providedPorts() {
        return{ BT::InputPort<uint8_t>("table"), BT::OutputPort<std::vector<Object>>("contents") };
    }
private:
    Object ordered_object;
    std::shared_ptr<Object>& delivered_object;
    ros::Publisher publisher;
};

#endif //EXPLAINER_BT_EXPLAIN_CONTRAST_H
