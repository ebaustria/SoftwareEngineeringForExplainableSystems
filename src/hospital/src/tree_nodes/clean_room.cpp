#include "tree_nodes/clean_room.h"

CleanRoom::CleanRoom(const std::string& name, const NodeConfiguration& config) : SyncActionNode(name, config) {}

NodeStatus CleanRoom::tick() {
    bool is_dirty;
    uint8_t room;
    RobotState state{};
    KnowledgeBase::set_current_subtask(this);

    if (!getInput<bool>("is_dirty", is_dirty)) {
        return NodeStatus::FAILURE;
    }
    if (!getInput<RobotState>("state", state)) {
        return NodeStatus::FAILURE;
    }
    if (!getInput<uint8_t>("room", room)) {
        return NodeStatus::FAILURE;
    }

    if (is_dirty) {
        if (state.cleaning_supplies > 0) {
            ROS_INFO("Commencing cleaning.");
            long_sleep();
            --state.cleaning_supplies;
            bool is_dirty = false;
            KnowledgeBase::update_state(state, room, is_dirty);
            ROS_INFO("Room cleaning successful.");
            return NodeStatus::SUCCESS;
        }
        ROS_ERROR("Failed to clean room. cleaning_supplies: %d", state.cleaning_supplies);
        KnowledgeBase::set_failure_reason(FailureReason::no_cleaning_supplies);
        return NodeStatus::FAILURE;
    }

    ROS_WARN("Skipping room.");
    return NodeStatus::SKIPPED;
}

PortsList CleanRoom::providedPorts() {
    return{ InputPort<bool>("is_dirty"), InputPort<uint8_t>("room"), InputPort<RobotState>("state") };
}
