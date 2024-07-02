#ifndef HOSPITAL_HANDLE_PATIENT_REQUEST_H
#define HOSPITAL_HANDLE_PATIENT_REQUEST_H

#include <string>
#include "core/nav_utils.h"
#include "core/knowledge_base.h"
#include <behaviortree_cpp/bt_factory.h>


using namespace BT;

class HandlePatientRequest : public SyncActionNode {
public:
    HandlePatientRequest(const std::string& name, const NodeConfiguration& config)
            : SyncActionNode(name, config) {}

    void send_output(RobotState& state, std::string& patient) {
        PatientRequest new_request = PatientRequest::none;
        KnowledgeBase::update_state(state, patient, new_request);
    }

    NodeStatus tick() override {
        std::string patient;
        PatientRequest request{};
        RobotState state{};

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
                --state.snacks;
                send_output(state, patient);
                ROS_INFO("Finished providing snack to patient.");
                return NodeStatus::SUCCESS;
            }
        }

        if (request == PatientRequest::medication) {
            if (state.meds > 0) {
                --state.meds;
                // Need to create an object here so the compiler doesn't target the wrong method overload. Thank you C++.
                send_output(state, patient);
                ROS_INFO("Finished providing medication to patient.");
                return NodeStatus::SUCCESS;
            }
        }

        if (request == PatientRequest::nurse) {
            send_output(state, patient);
            ROS_INFO("Contacting nurse for patient.");
            return NodeStatus::SUCCESS;
        }

        if (request == PatientRequest::none) {
            ROS_WARN("Patient has no request. Skipping.");
            return NodeStatus::SKIPPED;
        }

        ROS_ERROR("Unable to provide patient with assistance!");
        ROS_ERROR("Snacks: %d", state.snacks);
        ROS_ERROR("meds: %d", state.meds);
        return NodeStatus::FAILURE;
    }

    // TODO Update state with output ports
    static PortsList providedPorts() {
        return{ InputPort<PatientRequest>("request"), InputPort<std::string>("patient"), InputPort<RobotState>("state") };
    }
private:
};

#endif //HOSPITAL_HANDLE_PATIENT_REQUEST_H
