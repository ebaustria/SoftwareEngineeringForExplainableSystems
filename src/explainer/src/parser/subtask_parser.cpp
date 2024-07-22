#include "parser/subtask_parser.h"

SubtaskParser::SubtaskParser(uint16_t uid, int16_t role, RawExpPtr& raw_explanation) : AbstractParser(uid, role), _raw_explanation(raw_explanation) {
    _matching_id = _uid == _raw_explanation->current_task.assigner.uid;
}

void SubtaskParser::setup() {

}

std::string SubtaskParser::build_doctor_explanation() {
    std::string parsed_explanation;

    parsed_explanation
    .append("Currently I'm ").append(convert_task_name_to_explanation(_raw_explanation->current_task.name)).append(" which was requested by ");

    if (!_matching_id) {
        parsed_explanation.append("the ").append(convert_role_id_to_name(_raw_explanation->current_task.assigner.role)).append(" with ID: ").append(std::to_string(_raw_explanation->current_task.assigner.uid));
    } else {
        parsed_explanation.append("you.");
    }

    parsed_explanation
    .append(" and to fulfill it I have the subgoal: ").append(_raw_explanation->subtask.name).append(" with ")
    .append("\n")
    .append("ID: ").append(std::to_string(_raw_explanation->subtask.uid)).append(" and ")
    .append("\n")
    .append("Path: ").append(_raw_explanation->subtask.path).append(" and ")
    .append("\n")
    .append("Type: ").append(std::to_string(_raw_explanation->subtask.type)).append(".")
    .append("\n")
    .append("If you need anything, this is my current location: ")
    .append("\n")
    .append("X-Coord: " + std::to_string(_raw_explanation->current_pose.pose.position.x))
    .append("\n")
    .append("Y-Coord: " + std::to_string(_raw_explanation->current_pose.pose.position.y))
    .append("\n")
    .append("Z-Coord: " + std::to_string(_raw_explanation->current_pose.pose.position.z));

    return parsed_explanation;
}

std::string SubtaskParser::detailed_patient_explanation() {
    std::string parsed_explanation;

    parsed_explanation
    .append("Dear patient,\n")
    .append("the current thing I do is ").append(convert_task_name_to_explanation(_raw_explanation->current_task.name)).append(" which you requested earlier.")
    .append("\n")
    .append("Therefore the current Subtask I'm working on is: ").append(_raw_explanation->subtask.name).append(".")
    .append("\n")
    .append("If you need anything, this is my current location: ")
    .append("\n")
    .append("X-Coord: " + std::to_string(_raw_explanation->current_pose.pose.position.x))
    .append("\n")
    .append("Y-Coord: " + std::to_string(_raw_explanation->current_pose.pose.position.y))
    .append("\n")
    .append("Z-Coord: " + std::to_string(_raw_explanation->current_pose.pose.position.z))
    .append("\n")
    .append("Don't hesitate to ask!");

    return parsed_explanation;
}

std::string SubtaskParser::general_patient_explanation() {
    std::string parsed_explanation;

    parsed_explanation
    .append("Dear patient,\n")
    .append("I am ").append(convert_task_name_to_explanation(_raw_explanation->current_task.name)).append(" right now and therefore")
    .append("\n")
    .append("I am doing the subtask: ").append(_raw_explanation->subtask.name);

    return parsed_explanation;
}

std::string SubtaskParser::detailed_visitor_explanation() {
    std::string parsed_explanation;

    parsed_explanation
    .append("Dear Visitor,\n")
    .append("I'm ").append(_raw_explanation->current_task.name).append(" right now.")
    .append("\n")
    .append("Therefore the current Subtask I'm working on is: ").append(_raw_explanation->subtask.name).append(".")
    .append("\n")
    .append("If you need anything, this is my current location: ")
    .append("\n")
    .append("X-Coord: " + std::to_string(_raw_explanation->current_pose.pose.position.x))
    .append("\n")
    .append("Y-Coord: " + std::to_string(_raw_explanation->current_pose.pose.position.y))
    .append("\n")
    .append("Z-Coord: " + std::to_string(_raw_explanation->current_pose.pose.position.z))
    .append("\n")
    .append("Just ask me!");

    return parsed_explanation;
}

std::string SubtaskParser::general_visitor_explanation() {
    std::string parsed_explanation;

    parsed_explanation
    .append("Dear Visitor, ")
    .append("\n")
    .append("I'm sorry, but I am not allowed to provide this information.")
    .append("\n")
    .append("May I help in another way?");

    return parsed_explanation;
}
