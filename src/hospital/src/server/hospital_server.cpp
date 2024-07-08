#include "server/hospital_server.h"

#include <core/json.hpp>
#include <scheduler/priority_scheduler.h>

HospitalServer::HospitalServer() {
    hospital_server = node_handle_server.advertiseService("explainer_hospital_service", &HospitalServer::handle_request, this);
    ROS_INFO("Hospital-Server is ready!");
}


bool HospitalServer::handle_request(explainer_srvs::explainer_hospital_service::Request &req, explainer_srvs::explainer_hospital_service::Response &res) {
    ROS_INFO("The following request was sent by the explainer server: ");
    ROS_INFO("Request_Type: %i", req.data.request_type);

    //TODO: Send all information --> Add KnowledgeBase to Dependencies to access subtask
    // Send all as JSON

    if (const int8_t request_type = req.data.request_type; request_type == 0) {
        // TODO: Get current task
        nlohmann::json explainer_hospital_response_json_data;
        explainer_hospital_response_json_data["name"] = current_task->name();
        explainer_hospital_response_json_data["status"] = toStr(*current_task_status);

        res.data.response_data = explainer_hospital_response_json_data.dump();
        res.data.success = true;
    } else if (request_type == 1) {
        // TODO: Get last task from history
        nlohmann::json explainer_hospital_response_json_data;
        explainer_hospital_response_json_data["name"] = current_task->priority_scheduler->history().front()->name;
        explainer_hospital_response_json_data["status"] = toStr(current_task->priority_scheduler->history().front()->status);

        res.data.response_data = explainer_hospital_response_json_data.dump();
        res.data.success = true;
    } else if(request_type == 2) {
        // TODO: What will you do next?
        nlohmann::json explainer_hospital_response_json_data;
        explainer_hospital_response_json_data["name"] = current_task->priority_scheduler->index(1)->name();

        res.data.response_data = explainer_hospital_response_json_data.dump();
        res.data.success = true;
    } else {
        // No valid request_type
        res.data.success = false;
        return false;
    }

    return true;
}

void HospitalServer::set_parameters(AbstractTask *current_task, NodeStatus* status) {
    this->current_task = current_task;
    this->current_task_status = status;
}



