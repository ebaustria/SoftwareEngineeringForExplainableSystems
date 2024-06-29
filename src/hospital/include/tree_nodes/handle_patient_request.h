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
        RobotState state{};

        if (!getInput<PatientRequest>("request", request)) {
            return NodeStatus::FAILURE;
        }
        if (!getInput<RobotState>("state", state)) {
            return NodeStatus::FAILURE;
        }

        if (request == PatientRequest::snack) {
            if (state.snacks > 0) {
                --state.snacks;
                // TODO Double check setOutput calls
                setOutput("state", state);
                std::cout << "Finished providing snack to patient." << std::endl;
                return NodeStatus::SUCCESS;
            }
        }

        if (request == PatientRequest::medication) {
            if (state.meds > 0) {
                --state.meds;
                setOutput("state", state);
                std::cout << "Finished providing medication to patient." << std::endl;
                return NodeStatus::SUCCESS;
            }
        }

        std::cout << "Unable to provide patient with assistance!" << std::endl;
        std::cout << "snacks: " << state.snacks << std::endl;
        std::cout << "meds: " << state.meds << std::endl;
        return NodeStatus::FAILURE;
    }

    // TODO Update state with output ports
    static PortsList providedPorts() {
        return{ InputPort<PatientRequest>("request"), BidirectionalPort<RobotState>("state") };
    }
private:
};

#endif //HOSPITAL_HANDLE_PATIENT_REQUEST_H
