#ifndef HOSPITAL_START_POINT_CONDITION_H
#define HOSPITAL_START_POINT_CONDITION_H

#include <string>
#include <core/nav_utils.h>
#include <behaviortree_cpp/bt_factory.h>


using namespace BT;

class StartPointCondition : public SyncActionNode {
public:
    StartPointCondition(const std::string& name, const NodeConfiguration& config)
            : SyncActionNode(name, config) {}

    NodeStatus tick() override {
        Position3D goal_container{};
        Position3D current_pos_container{};
        Subtask subtask{ name: this->name() };
        KnowledgeBase::set_current_subtask(subtask);

        if (!getInput<Position3D>("goal", goal_container)) {
            return NodeStatus::FAILURE;
        }
        if (!getInput<Position3D>("current_pos", current_pos_container)) {
            return NodeStatus::FAILURE;
        }

        if (check_goal_reached(current_pos_container, goal_container)) {
            return NodeStatus::SUCCESS;
        }

        return NodeStatus::FAILURE;
    }

    static PortsList providedPorts() {
        return{ InputPort<Position3D>("goal"), InputPort<Position3D>("current_pos") };
    }
private:
};

#endif //HOSPITAL_START_POINT_CONDITION_H
