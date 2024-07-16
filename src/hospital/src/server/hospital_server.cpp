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
    Person* assigner = current_assigner();
    subtask.assigner.id = assigner->id;
    subtask.assigner.role = derive_role(assigner);

    raw_explanation.subtask = subtask;
    raw_explanation.current_pose = *robot_state->current_pose;
    raw_explanation.failure_reason = robot_state->failure_reason;
    raw_explanation.current_task = current_task_msg();
    raw_explanation.last_task = last_task_msg();
    raw_explanation.next_task = next_task_msg();

    res.explanation = raw_explanation;

    return true;
}

Person* HospitalServer::current_assigner() {
    AbstractTask* task = _priority_scheduler->top();
    assert(task != 0);

    Person* assigner = task->assigner();
    assert(assigner != 0);

    return assigner;
}

// TODO Maybe these methods should be moved to PriorityQueue.
hospital_msgs::CurrentTask HospitalServer::current_task_msg() {
    hospital_msgs::CurrentTask current_task_msg;

    if (_priority_scheduler->is_empty()) {
        current_task_msg.name = "None";
        current_task_msg.assigner.id = -1;
        current_task_msg.assigner.role = -1;
        return current_task_msg;
    }

    AbstractTask* task = _priority_scheduler->top();
    assert(task != 0);

    Person* assigner = task->assigner();
    assert(assigner != 0);

    current_task_msg.name = task->name();
    current_task_msg.assigner.id = assigner->id;
    current_task_msg.assigner.role = derive_role(assigner);
    return current_task_msg;
}

hospital_msgs::LastTask HospitalServer::last_task_msg() {
    hospital_msgs::LastTask last_task_msg;

    if (_priority_scheduler->history().empty()) {
        last_task_msg.name = "None";
        last_task_msg.assigner.id = -1;
        last_task_msg.assigner.role = -1;
        return last_task_msg;
    }

    HistoryTask* last_task = _priority_scheduler->history().at(0);
    assert(last_task != 0);

    Person* assigner = last_task->assigner;
    assert(assigner != 0);

    last_task_msg.name = last_task->name;
    last_task_msg.assigner.id = assigner->id;
    last_task_msg.assigner.role = derive_role(assigner);
    return last_task_msg;
}

hospital_msgs::NextTask HospitalServer::next_task_msg() {
    hospital_msgs::NextTask next_task_msg;

    if (_priority_scheduler->size() < 2) {
        next_task_msg.name = "None";
        next_task_msg.assigner.id = -1;
        next_task_msg.assigner.role = -1;
        return next_task_msg;
    }

    AbstractTask* next_task = _priority_scheduler->index(1);
    assert(next_task != 0);

    Person* assigner = next_task->assigner();
    assert(assigner != 0);

    next_task_msg.name = next_task->name();
    next_task_msg.assigner.id = assigner->id;
    next_task_msg.assigner.role = derive_role(assigner);
    return next_task_msg;
}

Role HospitalServer::derive_role(Person* person) {
    Visitor* visitor = dynamic_cast<Visitor*>(person);
    if (visitor) {
        return Role::visitor;
    }
    Patient* patient = dynamic_cast<Patient*>(person);
    if (patient) {
        return Role::patient;
    }
    return Role::medical_professional;
}
