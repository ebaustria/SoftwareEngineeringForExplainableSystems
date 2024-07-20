#include "parser/current_task_parser.h"

CurrentTaskParser::CurrentTaskParser(hospital_msgs::Person& explainee, hospital_msgs::RawExplanation& raw_explanation) : AbstractParser(explainee), _raw_explanation(raw_explanation) {
    hospital_msgs::CurrentTask current_task = _raw_explanation.current_task;
    _matching_id = _explainee.id == current_task.assigner.id;
}

void CurrentTaskParser::setup() {

}

std::string CurrentTaskParser::build_doctor_explanation() {
    std::string parsed_explanation;
    
    parsed_explanation
    .append("Currently I am doing the task: ").append(_raw_explanation.current_task.name)
    .append("\n")
    .append("For that purpose my current position is: ")
    .append("\n")
    .append("X-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.x))
    .append("\n")
    .append("Y-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.y))
    .append("\n")
    .append("Z-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.z));

    return parsed_explanation;
}

std::string CurrentTaskParser::build_patient_explanation() {
    std::string parsed_explanation;

    if (_matching_id) {
        // Detailed explanation
    } else {
        // Vague explanation
        parsed_explanation
        .append("Dear Patient, ")
        .append("currently I am doing the task: ").append(_raw_explanation.current_task.name)
        .append("\n")
        .append("Do you need anything else?");
    }

    return parsed_explanation;
}

std::string CurrentTaskParser::build_visitor_explanation() {
    std::string parsed_explanation;

    if (_matching_id) {
        // Detailed explanation
    } else {
        // Vague explanation
        // Visitor, Default in case of unknown permission type
        parsed_explanation
        .append("Dear Visitor, ")
        .append("\n")
        .append("I'm sorry, but I am not allowed to provide this information.")
        .append("\n")
        .append("May I help in another way?");
    }

    return parsed_explanation;
}
