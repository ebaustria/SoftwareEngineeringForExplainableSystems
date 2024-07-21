#ifndef HOSPITAL_HANDLE_PATIENT_REQUEST_H
#define HOSPITAL_HANDLE_PATIENT_REQUEST_H

#include <string>
#include "core/tree_node_utils.h"
#include "core/nav_utils.h"
#include "knowledge_base/knowledge_base.h"
#include <behaviortree_cpp/bt_factory.h>


using namespace BT;

class HandlePatientRequest : public SyncActionNode {
public:
    HandlePatientRequest(const std::string& name, const NodeConfiguration& config);

    void send_output(RobotState& state, uint16_t id);

    NodeStatus tick() override;

    // TODO Update state with output ports
    static PortsList providedPorts();
};

#endif //HOSPITAL_HANDLE_PATIENT_REQUEST_H
