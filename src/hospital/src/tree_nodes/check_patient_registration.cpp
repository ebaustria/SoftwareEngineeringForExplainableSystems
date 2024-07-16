#include "tree_nodes/check_patient_registration.h"

CheckPatientRegistration::CheckPatientRegistration(const std::string& name, const NodeConfiguration& config) : ConditionNode(name, config) {}

NodeStatus CheckPatientRegistration::check_registration(uint8_t id) {
    if (auto iter = patients.find(id); iter != patients.end()) {
        std::cout << "Patient with ID '" << id << "' was found." << std::endl;
        return NodeStatus::SUCCESS;
    }
    std::cout << "No patient found with ID '" << id << "'!" << std::endl;
    KnowledgeBase::set_failure_reason(FailureReason::nonexistent_patient);
    return NodeStatus::FAILURE;
}

NodeStatus CheckPatientRegistration::tick() {
    uint8_t patient_container{};
    KnowledgeBase::set_current_subtask(this);

    if (!getInput<uint8_t>("patient", patient_container)) {
        return NodeStatus::FAILURE;
    }

    return check_registration(patient_container);
}

PortsList CheckPatientRegistration::providedPorts() {
    return{ InputPort<uint8_t>("patient") };
}
