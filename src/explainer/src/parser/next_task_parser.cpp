#include "parser/next_task_parser.h"

NextTaskParser::NextTaskParser(uint16_t uid, int16_t role, hospital_msgs::NextTask& next_task) : AbstractParser(uid, role), _next_task(next_task) {
    _matching_id = _uid == _next_task.assigner.uid;
}

void NextTaskParser::setup() {

}

std::string NextTaskParser::build_doctor_explanation() {
    std::string parsed_explanation;

    parsed_explanation
    .append("The next thing I will do is: ").append(convert_task_name_to_explanation(_next_task.name)).append(" which was requested by ")
    .append("\n");
    if (!_matching_id) {
        parsed_explanation.append("the ").append(convert_role_id_to_name(_next_task.assigner.role)).append(" with ID: ").append(std::to_string(_next_task.assigner.uid));
    } else {
        parsed_explanation.append("you.");
    }
    parsed_explanation.append("\n");
    parsed_explanation.append("Are there any other things I can do to assist you?");

    return parsed_explanation;
}

std::string NextTaskParser::detailed_patient_explanation() {
    std::string parsed_explanation;

    parsed_explanation.append("Dear Patient, ")
    .append("\n");
    parsed_explanation.append("the next thing I will do is ").append(convert_task_name_to_explanation(_next_task.name)).append(" which you requested earlier.")
    .append("\n")
    .append("Do you wish to abort it or may I do anything else?");

    return parsed_explanation;
}

std::string NextTaskParser::general_patient_explanation() {
    std::string parsed_explanation;

    parsed_explanation
    .append("Dear Patient,\n")
    .append("the next thing I will do is: ").append(_next_task.name)
    .append("\n")
    .append("Can I help you with something else?");

    return parsed_explanation;
}

std::string NextTaskParser::detailed_visitor_explanation() {
    std::string parsed_explanation;

    parsed_explanation
    .append("Dear Visitor, ")
    .append("\n");
    parsed_explanation.append("currently I'm going after your task: ").append(convert_task_name_to_explanation(_next_task.name)).append(".")
    .append("\n")
    .append("If you need help in any other way, just ask me or a supervisor!");

    return parsed_explanation;
}

std::string NextTaskParser::general_visitor_explanation() {
    std::string parsed_explanation;

    parsed_explanation
    .append("Dear Visitor, ")
    .append("\n")
    .append("I'm sorry, but I am not allowed to provide this information.")
    .append("\n")
    .append("May I help in another way?");

    return parsed_explanation;
}
