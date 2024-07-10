#include "server/hospital_server.h"
#include <core/json.hpp>

HospitalServer::HospitalServer(PriorityScheduler* priority_scheduler) : _priority_scheduler(priority_scheduler) {
    hospital_server = _node_handle.advertiseService("raw_explanation_service", &HospitalServer::handle_request, this);
    ROS_INFO("Hospital-Server is ready!");
}


bool HospitalServer::handle_request(hospital_msgs::GetRawExplanation::Request &req, hospital_msgs::GetRawExplanation::Response &res) {
    ROS_INFO("The following request was sent by the explainer server: ");

    RobotState* robot_state = KnowledgeBase::robot_state();
    hospital_msgs::Subtask subtask;
    hospital_msgs::RawExplanation raw_explanation;

    assert(robot_state != 0);

    // TODO Consider adding more checks here.
    subtask.name = robot_state->current_subtask.name;
    subtask.path = robot_state->current_subtask.path;
    subtask.type = static_cast<uint8_t>(robot_state->current_subtask.type);
    subtask.uid = robot_state->current_subtask.uid;

    raw_explanation.subtask = subtask;
    raw_explanation.current_pose = *robot_state->current_pose;
    raw_explanation.failure_reason = robot_state->failure_reason;
    raw_explanation.current_task.name = current_task();
    raw_explanation.last_task.name = last_task();
    raw_explanation.next_task.name = next_task();

    res.explanation = raw_explanation;

    return true;
}

// TODO Maybe these methods should be moved to PriorityQueue.
std::string HospitalServer::current_task() {
    if (!_priority_scheduler->size()) {
        return "None";
    }
    AbstractTask* task = _priority_scheduler->top();
    assert(task != 0);

    return task->name();
}

std::string HospitalServer::last_task() {
    if (_priority_scheduler->history().empty()) {
        return "None";
    }

    HistoryTask* last_task = _priority_scheduler->history().at(0);

    assert(last_task != 0);

    return last_task->name;
}

std::string HospitalServer::next_task() {
    if (_priority_scheduler->size() < 2) {
        return "None";
    }

    AbstractTask* next_task = _priority_scheduler->index(1);
    assert(next_task != 0);

    return next_task->name();
}