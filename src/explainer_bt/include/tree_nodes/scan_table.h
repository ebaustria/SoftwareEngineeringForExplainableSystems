#ifndef EXPLAINER_BT_SCAN_TABLE_H
#define EXPLAINER_BT_SCAN_TABLE_H

#include <string>
#include "common_structs.h"
#include <behaviortree_cpp/bt_factory.h>


using namespace BT;

class ScanTable : public BT::SyncActionNode {
public:
    ScanTable(const std::string& name, const BT::NodeConfiguration& config, int& unsearched_t)
            : BT::SyncActionNode(name, config), unsearched_tables(unsearched_t) {}

    BT::NodeStatus tick() override {
        std::vector<Object> contents;
        Object pringles;
        pringles.name = "pringles";
        pringles.category = ObjCategory::SNACK;

        contents.push_back(pringles);

        Object chips;
        chips.name = "chips";
        chips.category = ObjCategory::SNACK;

        contents.push_back(chips);

        std::cout << "ScanTable: " << contents.at(0).name << ", " << contents.at(1).name << std::endl;
        setOutput<std::vector<Object>>("contents", contents);
        unsearched_tables--;
        return NodeStatus::SUCCESS;
    }

    static BT::PortsList providedPorts() {
        return{ BT::InputPort<uint8_t>("table"), BT::OutputPort<std::vector<Object>>("contents") };
    }
private:
    int& unsearched_tables;
};

#endif //EXPLAINER_BT_SCAN_TABLE_H
