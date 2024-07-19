#ifndef HOSPITAL_CLEAN_ROOM_H
#define HOSPITAL_CLEAN_ROOM_H

#include <string>
#include "core/tree_node_utils.h"
#include <core/nav_utils.h>
#include "knowledge_base/knowledge_base.h"
#include <behaviortree_cpp/bt_factory.h>


using namespace BT;

class CleanRoom : public SyncActionNode {
public:
    CleanRoom(const std::string& name, const NodeConfiguration& config);

    NodeStatus tick() override;
    static PortsList providedPorts();
};

#endif //HOSPITAL_CLEAN_ROOM_H
