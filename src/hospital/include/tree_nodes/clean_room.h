#ifndef HOSPITAL_CLEAN_ROOM_H
#define HOSPITAL_CLEAN_ROOM_H

#include <string>
#include "core/common_utils.h"
#include <core/nav_utils.h>
#include "core/knowledge_base.h"
#include <behaviortree_cpp/bt_factory.h>


using namespace BT;

class CleanRoom : public SyncActionNode {
public:
    CleanRoom(const std::string& name, const NodeConfiguration& config)
            : SyncActionNode(name, config) {}

    NodeStatus tick() override {
        bool is_dirty;
        std::string room;
        RobotState state{};
        Subtask subtask{ name: this->name() };
        KnowledgeBase::set_current_subtask(subtask);

        if (!getInput<bool>("is_dirty", is_dirty)) {
            return NodeStatus::FAILURE;
        }
        if (!getInput<RobotState>("state", state)) {
            return NodeStatus::FAILURE;
        }
        if (!getInput<std::string>("room", room)) {
            return NodeStatus::FAILURE;
        }

        if (is_dirty) {
            if (state.cleaning_supplies > 0) {
                ROS_INFO("Commencing cleaning.");
                long_sleep();
                --state.cleaning_supplies;
                // TODO Consider passing incomplete room object via input port
                KnowledgeBase::update_state(state, room, false);
                ROS_INFO("Room cleaning successful.");
                return NodeStatus::SUCCESS;
            }
            ROS_ERROR("Failed to clean room. cleaning_supplies: %d", state.cleaning_supplies);
            return NodeStatus::FAILURE;
        }

        ROS_WARN("Skipping room.");
        return NodeStatus::SKIPPED;
    }

    // TODO Update state with output ports
    static PortsList providedPorts() {
        return{ InputPort<bool>("is_dirty"), InputPort<std::string>("room"), InputPort<RobotState>("state") };
    }
private:
};

#endif //HOSPITAL_CLEAN_ROOM_H
