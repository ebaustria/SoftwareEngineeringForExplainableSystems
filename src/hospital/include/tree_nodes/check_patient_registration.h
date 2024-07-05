#ifndef HOSPITAL_CHECK_PATIENT_REGISTRATION_H
#define HOSPITAL_CHECK_PATIENT_REGISTRATION_H

#include "string"
#include "core/tree_node_utils.h"
#include "core/knowledge_base.h"
#include "core/nav_utils.h"
#include "behaviortree_cpp/bt_factory.h"


using namespace BT;

NodeStatus check_registration(std::string name) {
    if (auto iter = patients.find(name); iter != patients.end()) {
        std::cout << "Patient with name '" << name << "' was found." << std::endl;
        return NodeStatus::SUCCESS;
    }
    std::cout << "No patient found with name '" << name << "'!" << std::endl;
    KnowledgeBase::set_failure_reason(FailureReason::nonexistent_patient);
    return NodeStatus::FAILURE;
}

class CheckPatientRegistration : public ConditionNode {
public:
    CheckPatientRegistration(const std::string& name, const NodeConfiguration& config)
            : ConditionNode(name, config) {}

    NodeStatus tick() override {
        std::string patient_container{};
        KnowledgeBase::set_current_subtask(this);

        if (!getInput<std::string>("patient", patient_container)) {
            return NodeStatus::FAILURE;
        }

        return check_registration(patient_container);
    }

    static PortsList providedPorts() {
        return{ InputPort<std::string>("patient") };
    }
private:
};

#endif //HOSPITAL_CHECK_PATIENT_REGISTRATION_H
