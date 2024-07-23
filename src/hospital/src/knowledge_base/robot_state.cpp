#include "knowledge_base/robot_state.h"

void RobotState::init_scenario_a(PoseSharedPtr pose) {
    init_base(pose);
    _snacks = 1;
    _meds = 0;
    _cleaning_supplies = 1;
}

void RobotState::init_scenario_b(PoseSharedPtr pose) {
    init_base(pose);
    _snacks = 3;
    _meds = 4;
    _cleaning_supplies = 2;
}

void RobotState::init_base(PoseSharedPtr pose) {
    _failure_explanations[FailureReason::missing_server] = "There is no action server to handle movement.";
    _failure_explanations[FailureReason::aborted_by_server] = "The action server aborted the movement action.";
    _failure_explanations[FailureReason::rejected_by_server] = "The action server rejected the movement request.";
    _failure_explanations[FailureReason::no_cleaning_supplies] = "Tiago did not have enough cleaning supplies to complete the cleaning task.";
    _failure_explanations[FailureReason::no_medication] = "Tiago is out of medication.";
    _failure_explanations[FailureReason::no_snacks] = "Tiago is out of snacks.";
    _failure_explanations[FailureReason::too_contaminated] = "The room is too dirty for Tiago to clean";
    _current_pose = pose;
}

TaskSharedPtr RobotState::current_task() {
    return _current_task;
}

void RobotState::set_current_task(TaskSharedPtr current_task) {
    _current_task = current_task;
}

void RobotState::snacks(int s) {
    _snacks = s;
}

void RobotState::meds(int m) {
    _meds = m;
}

void RobotState::cleaning_supplies(int cs) {
    _cleaning_supplies = cs;
}

void RobotState::current_subtask(Subtask& subtask) {
    _current_subtask = subtask;
}

int RobotState::snacks() {
    return _snacks;
}

int RobotState::meds() {
    return _meds;
}

int RobotState::cleaning_supplies() {
    return _cleaning_supplies;
}

PoseSharedPtr RobotState::current_pose() {
    return _current_pose;
}

Subtask RobotState::current_subtask() {
    return _current_subtask;
}

void RobotState::set_last_failure(FailureReason reason) {
    std::string failure_explanation = _failure_explanations.find(reason)->second;
    FailedTask last_failure;

    last_failure.failure_reason = failure_explanation;
    last_failure.assigner = _current_task->assigner();
    last_failure.priority = _current_task->priority();
    last_failure.task_name = _current_task->name();

    _last_failure = last_failure;
}

FailedTask RobotState::last_failure() {
    return _last_failure;
}
