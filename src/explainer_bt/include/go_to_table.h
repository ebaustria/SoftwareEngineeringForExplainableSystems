#include <behaviortree_cpp/bt_factory.h>
#include <ros/ros.h>

#ifndef EXPLAINER_BT_GO_TO_TABLE_H
#define EXPLAINER_BT_GO_TO_TABLE_H

struct Pose2D {
    double x, y, z;
};

struct Orientation {
    double x, y, z, w;
};

namespace chr = std::chrono;

class GoToTable : public BT::StatefulActionNode {
public:
    GoToTable(const std::string& name, const BT::NodeConfig& config) :
            BT::StatefulActionNode(name, config)
    {}

    static BT::PortsList providedPorts() {
        return { BT::InputPort<Pose2D>("goal"), BT::InputPort<Orientation>("orientation") };
    }

    BT::NodeStatus onStart() override;

    BT::NodeStatus onRunning() override;

    void onHalted() override;

private:
    Pose2D goal;
    chr::system_clock::time_point completion_time;
};

#endif //EXPLAINER_BT_GO_TO_TABLE_H
