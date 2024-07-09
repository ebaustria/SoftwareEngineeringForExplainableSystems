#include "server/hospital_server.h"
#include <core/json.hpp>

HospitalServer::HospitalServer(PriorityScheduler* priority_scheduler) : _priority_scheduler(priority_scheduler) {
    hospital_server = node_handle_server.advertiseService("raw_explanation_service", &HospitalServer::handle_request, this);
    ROS_INFO("Hospital-Server is ready!");
}


bool HospitalServer::handle_request(hospital_msgs::GetRawExplanation::Request &req, hospital_msgs::GetRawExplanation::Response &res) {
    ROS_INFO("The following request was sent by the explainer server: ");
    // ROS_INFO("Request_Type: %i", req.request);

    //TODO: Send all information --> Add KnowledgeBase to Dependencies to access subtask
    // Send all as JSON
    nlohmann::json explainer_hospital_response_json_data;
    explainer_hospital_response_json_data["name"] = current_task->name();
    explainer_hospital_response_json_data["status"] = toStr(*current_task_status);

    RobotState* robot_state = KnowledgeBase::robot_state();
    hospital_msgs::Subtask subtask;
    hospital_msgs::RawExplanation raw_explanation;

    subtask.name = robot_state->current_subtask.name;
    subtask.path = robot_state->current_subtask.path;
    subtask.type = static_cast<uint8_t>(robot_state->current_subtask.type);
    subtask.uid = robot_state->current_subtask.uid;

    raw_explanation.subtask = subtask;
    raw_explanation.current_pose = *robot_state->current_pose;
    raw_explanation.failure_reason = robot_state->failure_reason;
    raw_explanation.current_task = _priority_scheduler->top()->name();
    raw_explanation.last_task = _priority_scheduler->history().at(0)->name;
    // TODO Add index check here.
    raw_explanation.next_task = _priority_scheduler->index(1)->name();

    res.explanation = raw_explanation;

    // res.response_data = explainer_hospital_response_json_data.dump();
/*
    if (const int8_t request_type = req.request; request_type == 0) {
        // TODO: Get current task
        nlohmann::json explainer_hospital_response_json_data;
        explainer_hospital_response_json_data["name"] = current_task->name();
        explainer_hospital_response_json_data["status"] = toStr(*current_task_status);

        res.response_data = explainer_hospital_response_json_data.dump();
        res.success = true;
    } else if (request_type == 1) {
        // TODO: Get last task from history
        nlohmann::json explainer_hospital_response_json_data;
        explainer_hospital_response_json_data["name"] = current_task->priority_scheduler->history().front()->name;
        explainer_hospital_response_json_data["status"] = toStr(current_task->priority_scheduler->history().front()->status);

        res.response_data = explainer_hospital_response_json_data.dump();
        res.success = true;
    } else if(request_type == 2) {
        // TODO: What will you do next?
        nlohmann::json explainer_hospital_response_json_data;
        explainer_hospital_response_json_data["name"] = current_task->priority_scheduler->index(1)->name();

        res.response_data = explainer_hospital_response_json_data.dump();
        res.success = true;
    } else {
        // No valid request_type
        res.success = false;
        return false;
    }
    */

    return true;
}

void HospitalServer::set_parameters(AbstractTask *current_task, NodeStatus* status) {
    this->current_task = current_task;
    this->current_task_status = status;
}



