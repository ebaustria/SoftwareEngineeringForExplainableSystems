#include "parser/current_task_parser.h"

CurrentTaskParser::CurrentTaskParser(uint16_t uid, int16_t role, hospital_msgs::RawExplanation& raw_explanation) : AbstractParser(uid, role), _raw_explanation(raw_explanation) {
    hospital_msgs::CurrentTask current_task = _raw_explanation.current_task;
    _matching_id = _uid == current_task.assigner.uid;
}

void CurrentTaskParser::setup() {

}

std::string CurrentTaskParser::build_doctor_explanation() {
    std::string parsed_explanation;
    hospital_msgs::CurrentTask current_task = _raw_explanation.current_task;

    parsed_explanation
    .append("Currently I'm ").append(convert_task_name_to_explanation(current_task.name)).append(". This was requested by ");

    if (!_matching_id) {
        parsed_explanation.append("the ").append(convert_role_id_to_name(current_task.assigner.role)).append(" with ID: ").append(std::to_string(current_task.assigner.uid));
    } else {
        parsed_explanation.append("you.");
    }

    parsed_explanation
    .append("\n")
    .append("Therefore you can find me here: ")
    .append("\n")
    .append("X-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.x))
    .append("\n")
    .append("Y-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.y))
    .append("\n")
    .append("Z-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.z));

    return parsed_explanation;
}

std::string CurrentTaskParser::detailed_patient_explanation() {
    std::string parsed_explanation;
    hospital_msgs::CurrentTask current_task = _raw_explanation.current_task;

    parsed_explanation.append("Dear patient,\n");
    parsed_explanation.append("I'm currently ").append(convert_task_name_to_explanation(current_task.name)).append(".");
    parsed_explanation.append("Therefore you can find me here: ")
    .append("\n")
    .append("X-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.x))
    .append("\n")
    .append("Y-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.y))
    .append("\n")
    .append("Z-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.z));

    return parsed_explanation;
}

std::string CurrentTaskParser::general_patient_explanation() {
    std::string parsed_explanation;
    hospital_msgs::CurrentTask current_task = _raw_explanation.current_task;

    parsed_explanation
    .append("Dear Patient,\n")
    .append("currently I am ").append(convert_task_name_to_explanation(current_task.name));

    return parsed_explanation;
}

std::string CurrentTaskParser::detailed_visitor_explanation() {
    std::string parsed_explanation;

    parsed_explanation.append("Dear Visitor,\n");
    parsed_explanation.append("currently I'm going for ").append(convert_task_name_to_explanation(_raw_explanation.current_task.name)).append(".")
    .append("\n")
    .append("If you need help in any other way, you can find me here: ")
    .append("X-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.x))
    .append("\n")
    .append("Y-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.y))
    .append("\n")
    .append("Z-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.z))
    .append("\n")
    .append("Just ask me or a supervisor!");

    return parsed_explanation;
}

std::string CurrentTaskParser::general_visitor_explanation() {
    std::string parsed_explanation;

    parsed_explanation.append("Dear Visitor,\n");
    parsed_explanation
    .append("I'm sorry, but I am not allowed to provide this information.")
    .append("\n")
    .append("May I help in another way? You can also ask the supervisor.");

    return parsed_explanation;
}
