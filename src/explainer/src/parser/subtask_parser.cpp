#include "parser/subtask_parser.h"

SubtaskParser::SubtaskParser(hospital_msgs::Person& explainee, hospital_msgs::RawExplanation& raw_explanation) : AbstractParser(_explainee), _raw_explanation(raw_explanation) {
    _matching_id = _explainee.id == _raw_explanation.current_task.assigner.id;
}

void SubtaskParser::setup() {

}

std::string SubtaskParser::build_doctor_explanation() {
    std::string parsed_explanation;

    parsed_explanation
    .append("I'm currently doing the task: ").append(_raw_explanation.current_task.name)
    .append(" and to fulfill it I have the subgoal: ").append(_raw_explanation.subtask.name).append(" with ")
    .append("\n")
    .append("ID: ").append(std::to_string(_raw_explanation.subtask.uid)).append(" and ")
    .append("\n")
    .append("Path: ").append(_raw_explanation.subtask.path).append(" and ")
    .append("\n")
    .append("Type: ").append(std::to_string(_raw_explanation.subtask.type)).append(".")
    .append("\n")
    .append("If you need anything, this is my current location: ")
    .append("\n")
    .append("X-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.x))
    .append("\n")
    .append("Y-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.y))
    .append("\n")
    .append("Z-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.z));

    return parsed_explanation;
}

std::string SubtaskParser::build_patient_explanation() {
    std::string parsed_explanation;

    if (_matching_id) {
        // Detailed explanation
    } else {
        // Vague explanation
        parsed_explanation
        .append("Dear Patient, ")
        .append("to fulfill my current task: ").append(_raw_explanation.current_task.name).append(", ")
        .append("\n")
        .append("I am currently doing: ").append(_raw_explanation.subtask.name);
    }

    return parsed_explanation;
}

std::string SubtaskParser::build_visitor_explanation() {
    std::string parsed_explanation;

    if (_matching_id) {
        // Detailed explanation
    } else {
        // Vague explanation
        parsed_explanation
        .append("Dear Visitor, ")
        .append("\n")
        .append("I'm sorry, but I am not allowed to provide this information.")
        .append("\n")
        .append("May I help in another way?");
    }

    return parsed_explanation;
}
