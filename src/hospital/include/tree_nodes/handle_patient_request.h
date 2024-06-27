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
        std::string request_container{};
        std::string state_container{};

        if (!getInput<std::string>("request", request_container)) {
            return NodeStatus::FAILURE;
        }
        if (!getInput<std::string>("state", state_container)) {
            return NodeStatus::FAILURE;
        }

        // TODO Actually deal with request
        return NodeStatus::SUCCESS;
    }

    static PortsList providedPorts() {
        return{ InputPort<std::string>("request"), InputPort<std::string>("state") };
    }
private:
};

#endif //HOSPITAL_HANDLE_PATIENT_REQUEST_H
