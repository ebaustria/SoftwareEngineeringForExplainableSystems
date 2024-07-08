#include "tree_nodes/start_point_condition.h"

StartPointCondition::StartPointCondition(const std::string& name, const NodeConfiguration& config) : ConditionNode(name, config) {}

NodeStatus StartPointCondition::tick() {
    Position3D goal_container{};
    Position3D current_pos_container{};
    KnowledgeBase::set_current_subtask(this);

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

PortsList StartPointCondition::providedPorts() {
    return{ InputPort<Position3D>("goal"), InputPort<Position3D>("current_pos") };
}
