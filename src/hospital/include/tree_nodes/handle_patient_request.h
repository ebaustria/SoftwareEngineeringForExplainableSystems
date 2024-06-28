#ifndef HOSPITAL_HANDLE_PATIENT_REQUEST_H
#define HOSPITAL_HANDLE_PATIENT_REQUEST_H

#include <string>
#include <core/nav_utils.h>
#include <behaviortree_cpp/bt_factory.h>


using namespace BT;

class HandlePatientRequest : public SyncActionNode {
public:
    HandlePatientRequest(const std::string& name, const NodeConfiguration& config)
            : SyncActionNode(name, config) {}

    NodeStatus tick() override {
        PatientRequest request{};
        State state{};

        if (!getInput<PatientRequest>("request", request)) {
            return NodeStatus::FAILURE;
        }
        if (!getInput<State>("state", state)) {
            return NodeStatus::FAILURE;
        }

        if (request == PatientRequest::snack) {
            if (state.snacks > 0) {
                --state.snacks;
                // TODO Double check setOutput calls
                setOutput("state", state);
                return NodeStatus::SUCCESS;
            }
        }

        if (request == PatientRequest::medication) {
            if (state.meds > 0) {
                --state.meds;
                setOutput("state", state);
                return NodeStatus::SUCCESS;
            }
        }

        return NodeStatus::FAILURE;
    }

    // TODO Update state with output ports
    static PortsList providedPorts() {
        return{ InputPort<PatientRequest>("request"), BidirectionalPort<State>("state") };
    }
private:
};

#endif //HOSPITAL_HANDLE_PATIENT_REQUEST_H
