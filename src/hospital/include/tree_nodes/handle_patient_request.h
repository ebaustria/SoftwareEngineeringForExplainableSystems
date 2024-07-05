#ifndef HOSPITAL_HANDLE_PATIENT_REQUEST_H
#define HOSPITAL_HANDLE_PATIENT_REQUEST_H

#include <string>
#include "core/tree_node_utils.h"
#include "core/nav_utils.h"
#include "core/knowledge_base.h"
#include <behaviortree_cpp/bt_factory.h>


using namespace BT;

class HandlePatientRequest : public SyncActionNode {
public:
    HandlePatientRequest(const std::string& name, const NodeConfiguration& config)
            : SyncActionNode(name, config) {}

    void send_output(RobotState& state, std::string& patient) {
        // Need to create an object here so the compiler doesn't target the wrong method overload. Thank you C++...
        PatientRequest new_request = PatientRequest::none;
        KnowledgeBase::update_state(state, patient, new_request);
    }

    NodeStatus tick() override {
        std::string patient;
        PatientRequest request{};
        RobotState state{};
        KnowledgeBase::set_current_subtask(this);

        if (!getInput<PatientRequest>("request", request)) {
            ROS_ERROR("No patient request received as input. Failing.");
            return NodeStatus::FAILURE;
        }
        if (!getInput<RobotState>("state", state)) {
            ROS_ERROR("No robot state received as input. Failing.");
            return NodeStatus::FAILURE;
        }
        if (!getInput<std::string>("patient", patient)) {
            ROS_ERROR("No patient name received as input. Failing.");
            return NodeStatus::FAILURE;
        }

        if (request == PatientRequest::snack) {
            if (state.snacks > 0) {
                ROS_INFO("Dispensing snack.");
                short_sleep();
                --state.snacks;
                send_output(state, patient);
                ROS_INFO("Finished providing snack to patient.");
                return NodeStatus::SUCCESS;
            }
            ROS_ERROR("Unable to provide patient with assistance! Snacks: %d", state.snacks);
            KnowledgeBase::set_failure_reason(FailureReason::no_snacks);
            return NodeStatus::FAILURE;
        }

        if (request == PatientRequest::medication) {
            if (state.meds > 0) {
                ROS_INFO("Dispensing medication.");
                short_sleep();
                --state.meds;
                send_output(state, patient);
                ROS_INFO("Finished providing medication to patient.");
                return NodeStatus::SUCCESS;
            }
            ROS_ERROR("Unable to provide patient with assistance! Meds: %d", state.meds);
            KnowledgeBase::set_failure_reason(FailureReason::no_medication);
            return NodeStatus::FAILURE;
        }

        if (request == PatientRequest::nurse) {
            ROS_INFO("Contacting nurse for patient.");
            short_sleep();
            send_output(state, patient);
            ROS_INFO("Finished contacting nurse.");
            return NodeStatus::SUCCESS;
        }

        if (request == PatientRequest::none) {
            ROS_WARN("Patient has no request. Skipping.");
            return NodeStatus::SKIPPED;
        }

        return NodeStatus::FAILURE;
    }

    // TODO Update state with output ports
    static PortsList providedPorts() {
        return{ InputPort<PatientRequest>("request"), InputPort<std::string>("patient"), InputPort<RobotState>("state") };
    }
private:
};

#endif //HOSPITAL_HANDLE_PATIENT_REQUEST_H
