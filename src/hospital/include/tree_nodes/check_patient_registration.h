#ifndef HOSPITAL_CHECK_PATIENT_REGISTRATION_H
#define HOSPITAL_CHECK_PATIENT_REGISTRATION_H

#include "string"
#include "core/tree_node_utils.h"
#include "knowledge_base/knowledge_base.h"
#include "core/nav_utils.h"
#include "behaviortree_cpp/bt_factory.h"

using namespace BT;

class CheckPatientRegistration : public ConditionNode {
public:
    CheckPatientRegistration(const std::string& name, const NodeConfiguration& config);

    NodeStatus check_registration(uint16_t id);
    NodeStatus tick() override;

    static PortsList providedPorts();
};

#endif //HOSPITAL_CHECK_PATIENT_REGISTRATION_H
