#include "tree_nodes/check_patient_registration.h"

CheckPatientRegistration::CheckPatientRegistration(const std::string& name, const NodeConfiguration& config) : ConditionNode(name, config) {}

NodeStatus CheckPatientRegistration::check_registration(std::string name) {
    if (auto iter = patients.find(name); iter != patients.end()) {
        std::cout << "Patient with name '" << name << "' was found." << std::endl;
        return NodeStatus::SUCCESS;
    }
    std::cout << "No patient found with name '" << name << "'!" << std::endl;
    KnowledgeBase::set_failure_reason(FailureReason::nonexistent_patient);
    return NodeStatus::FAILURE;
}

NodeStatus CheckPatientRegistration::tick() {
    std::string patient_container{};
    KnowledgeBase::set_current_subtask(this);

    if (!getInput<std::string>("patient", patient_container)) {
        return NodeStatus::FAILURE;
    }

    return check_registration(patient_container);
}

PortsList CheckPatientRegistration::providedPorts() {
    return{ InputPort<std::string>("patient") };
}
