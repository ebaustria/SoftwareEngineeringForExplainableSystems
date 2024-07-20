#include "parser/failure_cause_parser.h"

FailureCauseParser::FailureCauseParser(hospital_msgs::Person& explainee, hospital_msgs::RawExplanation& raw_explanation) : AbstractParser(_explainee), _raw_explanation(raw_explanation) {
    _failed_task = _raw_explanation.failed_task;
    _matching_id = _explainee.id == _failed_task.assigner.id;
}

void FailureCauseParser::setup() {

}

std::string FailureCauseParser::build_doctor_explanation() {
    std::string parsed_explanation;

    if (_failed_task.assigner.role == Role::invalid) {
        parsed_explanation
        .append("No failure has been registered yet.");
    } else {
        parsed_explanation
        .append("The most recent failed task has the following information:\n")
        .append("\tName: ").append(_failed_task.task_name).append("\n")
        .append("\tPriority: ").append(std::to_string(_failed_task.priority)).append("\n")
        .append("\tAssigner:\n")
        .append("\t\tID: ").append(std::to_string(_failed_task.assigner.id)).append("\n")
        .append("\t\tRole: ").append(std::to_string(_failed_task.assigner.role)).append("\n")
        .append("\tReason for failure: ").append(_failed_task.reason).append(".\n");
    }

    return parsed_explanation;
}

std::string FailureCauseParser::detailed_patient_explanation() {
    std::string parsed_explanation;

    if (_failed_task.assigner.role == Role::invalid) {
        return no_failure_patient_explanation();
    } else {
        parsed_explanation
        .append("The most recent failed task has the following information:\n")
        .append("\tName: ").append(_failed_task.task_name).append("\n")
        .append("\tPriority: ").append(std::to_string(_failed_task.priority)).append("\n")
        .append("\tAssigner:\n")
        .append("\t\tID: ").append(std::to_string(_failed_task.assigner.id)).append("\n")
        .append("\t\tRole: ").append(std::to_string(_failed_task.assigner.role)).append("\n")
        .append("\tReason for failure: ").append(_failed_task.reason).append(".\n");
    }

    return parsed_explanation;
}

std::string FailureCauseParser::general_patient_explanation() {
    std::string parsed_explanation;

    if (_failed_task.assigner.role == Role::invalid) {
        return no_failure_patient_explanation();
    } else {
        parsed_explanation
        .append("Dear patient,")
        .append("\n")
        .append("I'm sorry, but I am not allowed to provide this information.")
        .append("\n")
        .append("May I help in another way?\n");
    }

    return parsed_explanation;
}

std::string FailureCauseParser::detailed_visitor_explanation() {
    std::string parsed_explanation;

    if (_failed_task.assigner.role == Role::invalid) {
        no_failure_visitor_explanation();
    } else {
        parsed_explanation
        .append("The most recent failed task has the following information:\n")
        .append("\tName: ").append(_failed_task.task_name).append("\n")
        .append("\tPriority: ").append(std::to_string(_failed_task.priority)).append("\n")
        .append("\tAssigner:\n")
        .append("\t\tID: ").append(std::to_string(_failed_task.assigner.id)).append("\n")
        .append("\t\tRole: ").append(std::to_string(_failed_task.assigner.role)).append("\n")
        .append("\tReason for failure: ").append(_failed_task.reason).append(".\n");
    }

    return parsed_explanation;
}

std::string FailureCauseParser::general_visitor_explanation() {
    std::string parsed_explanation;

    if (_failed_task.assigner.role == Role::invalid) {
        no_failure_visitor_explanation();
    } else {
        parsed_explanation
        .append("Dear visitor,")
        .append("\n")
        .append("I'm sorry, but I am not allowed to provide this information.")
        .append("\n")
        .append("May I help in another way?\n");
    }

    return parsed_explanation;
}

std::string FailureCauseParser::no_failure_patient_explanation() {
    std::string parsed_explanation;

    parsed_explanation
    .append("Dear patient,")
    .append("\n")
    .append("No failure has been registered yet.")
    .append("\n")
    .append("Do you need anything else?\n");

    return parsed_explanation;
}

std::string FailureCauseParser::no_failure_visitor_explanation() {
    std::string parsed_explanation;

    parsed_explanation
    .append("Dear visitor,")
    .append("\n")
    .append("No failure has been registered yet.")
    .append("\n")
    .append("Do you need anything else?\n");

    return parsed_explanation;
}