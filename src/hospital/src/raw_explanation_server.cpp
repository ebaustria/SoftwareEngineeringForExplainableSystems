#include "raw_explanation_server.h"

RawExplanationServer::RawExplanationServer(PriorityScheduler* priority_scheduler) : _priority_scheduler(priority_scheduler) {
    _raw_explanation_server = _node_handle.advertiseService("raw_explanation_service", &RawExplanationServer::handle_request, this);
    ROS_INFO("[HOSPITAL_MAIN] Raw explanation server is ready!");
}


bool RawExplanationServer::handle_request(hospital_msgs::GetRawExplanation::Request &req, hospital_msgs::GetRawExplanation::Response &res) {
    ROS_INFO("[HOSPITAL_MAIN] The following request was sent by the explainer parser: ");

    RobotState* robot_state = KnowledgeBase::robot_state();
    hospital_msgs::Subtask subtask;
    hospital_msgs::RawExplanation raw_explanation;

    assert(robot_state != 0);

    // TODO Consider adding more checks here.
    Subtask current_subtask = robot_state->current_subtask();
    subtask.name = current_subtask.name;
    subtask.path = current_subtask.path;
    subtask.type = static_cast<int>(current_subtask.type);
    subtask.uid = current_subtask.uid;

    PersonSharedPtr assigner = current_assigner();
    subtask.assigner.uid = assigner->id;
    subtask.assigner.role = assigner->role;

    raw_explanation.subtask = subtask;
    raw_explanation.current_pose = *robot_state->current_pose();
    raw_explanation.failed_task = failed_task_msg();
    raw_explanation.current_task = current_task_msg();
    raw_explanation.last_task = last_task_msg();
    raw_explanation.next_task = next_task_msg();
    raw_explanation.assigner_tasks = next_assigner_tasks();

    res.explanation = raw_explanation;

    return true;
}

PersonSharedPtr RawExplanationServer::current_assigner() {
    TaskSharedPtr task = KnowledgeBase::robot_state()->current_task();
    assert(task != 0);

    PersonSharedPtr assigner = task->assigner();
    assert(assigner != 0);

    return assigner;
}

hospital_msgs::FailedTask RawExplanationServer::failed_task_msg() {
    hospital_msgs::FailedTask failed_task_msg;
    RobotState* robot_state = KnowledgeBase::robot_state();
    FailedTask failed_task = robot_state->last_failure();

    failed_task_msg.task_name = failed_task.task_name;
    failed_task_msg.reason = failed_task.failure_reason;
    failed_task_msg.priority = failed_task.priority;

    if (!failed_task.assigner) {
        failed_task_msg.assigner.uid = 0xFFFF;
        failed_task_msg.assigner.role = Role::invalid;
        return failed_task_msg;
    }

    failed_task_msg.assigner.uid = failed_task.assigner->id;
    failed_task_msg.assigner.role = failed_task.assigner->role;

    return failed_task_msg;
}

// TODO Maybe these methods should be moved to PriorityQueue.
hospital_msgs::CurrentTask RawExplanationServer::current_task_msg() {
    hospital_msgs::CurrentTask current_task_msg;

    if (_priority_scheduler->is_empty()) {
        current_task_msg.name = "None";
        current_task_msg.assigner.uid = -1;
        current_task_msg.assigner.role = -1;
        return current_task_msg;
    }

    TaskSharedPtr task = KnowledgeBase::robot_state()->current_task();
    assert(task != 0);

    PersonSharedPtr assigner = task->assigner();
    assert(assigner != 0);

    current_task_msg.name = task->name();
    current_task_msg.assigner.uid = assigner->id;
    current_task_msg.assigner.role = assigner->role;
    return current_task_msg;
}

hospital_msgs::LastTask RawExplanationServer::last_task_msg() {
    hospital_msgs::LastTask last_task_msg;

    if (_priority_scheduler->history().empty()) {
        last_task_msg.name = "None";
        last_task_msg.assigner.uid = -1;
        last_task_msg.assigner.role = -1;
        return last_task_msg;
    }

    HistoryTask* last_task = _priority_scheduler->history().at(0);
    assert(last_task != 0);

    PersonSharedPtr assigner = last_task->assigner;
    assert(assigner != 0);

    last_task_msg.name = last_task->name;
    last_task_msg.assigner.uid = assigner->id;
    last_task_msg.assigner.role = assigner->role;
    return last_task_msg;
}

hospital_msgs::NextTask RawExplanationServer::next_task_msg() {
    hospital_msgs::NextTask next_task_msg;

    if (_priority_scheduler->size() < 2) {
        next_task_msg.name = "None";
        next_task_msg.assigner.uid = -1;
        next_task_msg.assigner.role = -1;
        return next_task_msg;
    }

    TaskSharedPtr next_task = _priority_scheduler->index(1);
    assert(next_task != 0);

    PersonSharedPtr assigner = next_task->assigner();
    assert(assigner != 0);

    next_task_msg.name = next_task->name();
    next_task_msg.assigner.uid = assigner->id;
    next_task_msg.assigner.role = assigner->role;
    return next_task_msg;
}

std::vector<hospital_msgs::NextTask> RawExplanationServer::next_assigner_tasks() {
    std::vector<hospital_msgs::NextTask> next_assigner_tasks;
    for(int i = 0; i < _priority_scheduler->size() - 1; i++) {
        TaskSharedPtr current_task = _priority_scheduler->index(i);
        hospital_msgs::NextTask next_task;
        next_task.name = current_task->name();
        next_task.assigner.uid = current_task->assigner()->id;
        next_task.assigner.role = current_task->assigner()->role;
        next_assigner_tasks.push_back(next_task);
    }

    return next_assigner_tasks;
}

