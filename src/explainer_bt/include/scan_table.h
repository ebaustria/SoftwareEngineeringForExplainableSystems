#ifndef EXPLAINER_BT_SCAN_TABLE_H
#define EXPLAINER_BT_SCAN_TABLE_H

#include <string>
#include <behaviortree_cpp/bt_factory.h>

using namespace BT;

class ScanTable : public BT::SyncActionNode {
public:
    ScanTable(const std::string& name, const BT::NodeConfiguration& config)
            : BT::SyncActionNode(name, config) {}

    BT::NodeStatus tick() override {
        std::string contents = "pringles;chips";
        setOutput<std::string>("contents", contents);
        std::cout << "ScanTable: " << contents << std::endl;
        return NodeStatus::SUCCESS;
    }

    static BT::PortsList providedPorts() {
        return{ BT::OutputPort<std::string>("contents") };
    }
};

#endif //EXPLAINER_BT_SCAN_TABLE_H
