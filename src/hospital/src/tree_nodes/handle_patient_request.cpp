#include "tree_nodes/handle_patient_request.h"

HandlePatientRequest::HandlePatientRequest(const std::string& name, const NodeConfiguration& config) : SyncActionNode(name, config) {}

void HandlePatientRequest::send_output(RobotState& state, uint16_t id) {
    // Need to create an object here so the compiler doesn't target the wrong method overload. Thank you C++...
    PatientRequest new_request = PatientRequest::none;
    KnowledgeBase::update_state(state, id, new_request);
}

NodeStatus HandlePatientRequest::tick() {
    uint16_t patient_id;
    PatientRequest request{};
    RobotState state{};
    KnowledgeBase::set_current_subtask(this);

    if (!getInput<PatientRequest>("request", request)) {
        ROS_ERROR("[HOSPITAL_MAIN] No patient request received as input. Failing.");
        return NodeStatus::FAILURE;
    }
    if (!getInput<RobotState>("state", state)) {
        ROS_ERROR("[HOSPITAL_MAIN] No robot state received as input. Failing.");
        return NodeStatus::FAILURE;
    }
    if (!getInput<uint16_t>("patient", patient_id)) {
        ROS_ERROR("[HOSPITAL_MAIN] No patient name received as input. Failing.");
        return NodeStatus::FAILURE;
    }

    if (request == PatientRequest::snack) {
        int snacks = state.snacks();
        if (snacks > 0) {
            ROS_INFO("[HOSPITAL_MAIN] Dispensing snack.");
            short_sleep();
            --snacks;
            state.snacks(snacks);
            send_output(state, patient_id);
            ROS_INFO("[HOSPITAL_MAIN] Finished providing snack to patient.");
            return NodeStatus::SUCCESS;
        }
        ROS_ERROR("[HOSPITAL_MAIN] Unable to provide patient with assistance! Snacks: %d", snacks);
        KnowledgeBase::set_last_failure(FailureReason::no_snacks);
        return NodeStatus::FAILURE;
    }

    if (request == PatientRequest::medication) {
        int meds = state.meds();
        if (meds > 0) {
            ROS_INFO("[HOSPITAL_MAIN] Dispensing medication.");
            short_sleep();
            --meds;
            state.meds(meds);
            send_output(state, patient_id);
            ROS_INFO("[HOSPITAL_MAIN] Finished providing medication to patient.");
            return NodeStatus::SUCCESS;
        }
        ROS_ERROR("[HOSPITAL_MAIN] Unable to provide patient with assistance! Meds: %d", meds);
        KnowledgeBase::set_last_failure(FailureReason::no_medication);
        return NodeStatus::FAILURE;
    }

    if (request == PatientRequest::nurse) {
        ROS_INFO("[HOSPITAL_MAIN] Contacting nurse for patient.");
        short_sleep();
        send_output(state, patient_id);
        ROS_INFO("[HOSPITAL_MAIN] Finished contacting nurse.");
        return NodeStatus::SUCCESS;
    }

    if (request == PatientRequest::none) {
        ROS_WARN("[HOSPITAL_MAIN] Patient has no request. Skipping.");
        return NodeStatus::SKIPPED;
    }

    return NodeStatus::FAILURE;
}

PortsList HandlePatientRequest::providedPorts() {
    return{ InputPort<PatientRequest>("request"), InputPort<uint16_t>("patient"), InputPort<RobotState>("state") };
}
