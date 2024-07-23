#include "tree_nodes/clean_room.h"

CleanRoom::CleanRoom(const std::string& name, const NodeConfiguration& config) : SyncActionNode(name, config) {}

NodeStatus CleanRoom::tick() {
    ContaminationLevel contamination_level;
    uint16_t room;
    RobotState state{};
    KnowledgeBase::set_current_subtask(this);

    if (!getInput<ContaminationLevel>("contamination_level", contamination_level)) {
        return NodeStatus::FAILURE;
    }
    if (!getInput<RobotState>("state", state)) {
        return NodeStatus::FAILURE;
    }
    if (!getInput<uint16_t>("room", room)) {
        return NodeStatus::FAILURE;
    }

    if (contamination_level == ContaminationLevel::filthy) {
        ROS_ERROR("[HOSPITAL_MAIN] Failed to clean room. Contamination level is too high.");
        KnowledgeBase::set_last_failure(FailureReason::too_contaminated);
        return NodeStatus::FAILURE;
    }

    if (contamination_level == ContaminationLevel::dirty) {
        int cleaning_supplies = state.cleaning_supplies();
        if (cleaning_supplies > 0) {
            ROS_INFO("[HOSPITAL_MAIN] Commencing cleaning.");
            long_sleep();
            --cleaning_supplies;
            state.cleaning_supplies(cleaning_supplies);
            ContaminationLevel new_contam_level = ContaminationLevel::clean;
            KnowledgeBase::update_state(state, room, new_contam_level);
            ROS_INFO("[HOSPITAL_MAIN] Room cleaning successful.");
            return NodeStatus::SUCCESS;
        }
        ROS_ERROR("[HOSPITAL_MAIN] Failed to clean room. cleaning_supplies: %d", cleaning_supplies);
        KnowledgeBase::set_last_failure(FailureReason::no_cleaning_supplies);
        return NodeStatus::FAILURE;
    }

    ROS_WARN("[HOSPITAL_MAIN] Skipping room.");
    return NodeStatus::SKIPPED;
}

PortsList CleanRoom::providedPorts() {
    return{ InputPort<ContaminationLevel>("contamination_level"), InputPort<uint16_t>("room"), InputPort<RobotState>("state") };
}
