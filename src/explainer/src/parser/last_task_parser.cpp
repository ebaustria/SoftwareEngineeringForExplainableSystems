#include "parser/last_task_parser.h"

LastTaskParser::LastTaskParser(uint16_t uid, int16_t role, hospital_msgs::RawExplanation& raw_explanation) : AbstractParser(uid, role),
_last_task(raw_explanation.last_task), _current_task(raw_explanation.current_task) {
    _matching_id = _uid == _last_task.assigner.uid;
}

void LastTaskParser::setup() {

}

std::string LastTaskParser::build_doctor_explanation() {
    std::string parsed_explanation;

    if (_last_task.name != "None") {
        parsed_explanation
        .append("The last thing I did was ").append(convert_task_name_to_explanation(_last_task.name)).append(".")
        .append("\n")
        .append("It was requested by ");

        if (!_matching_id) {
            parsed_explanation.append("the ").append(convert_role_id_to_name(_last_task.assigner.role)).append(" with ID: ").append(std::to_string(_last_task.assigner.uid));
        } else {
            parsed_explanation.append("you.");
        }

        parsed_explanation
        .append("\n")
        .append("Are there any problems?");
    } else {
        parsed_explanation.append("There is no last Task, because I'm currently working on my first task which is ")
        .append(convert_task_name_to_explanation(_current_task.name)).append(".");
    }

    return parsed_explanation;
}

std::string LastTaskParser::detailed_patient_explanation() {
    std::string parsed_explanation;
    parsed_explanation.append("Dear Patient,\n");

    if (_last_task.name != "None") {
        parsed_explanation.append("I've just completed the task you gave me earlier which was ").append(convert_task_name_to_explanation(_last_task.name)).append(".")
        .append("\n")
        .append("Do you want me to do anything else?");
    } else {
        parsed_explanation.append("there is no last Task, because I'm currently working on my first task which is ")
        .append(convert_task_name_to_explanation(_current_task.name)).append(".")
        .append("\n")
        .append("Can I do something for you?");
    }

    return parsed_explanation;

}

std::string LastTaskParser::general_patient_explanation() {
    std::string parsed_explanation;
    parsed_explanation.append("Dear Patient,\n");

    if (_last_task.name != "None") {
        parsed_explanation
        .append("the last thing I did was: ").append(_last_task.name)
        .append("\n")
        .append("Can I help you with something else?");
    } else {
        parsed_explanation.append("there is no last Task, because I'm currently working on my first task which is ")
        .append(convert_task_name_to_explanation(_current_task.name)).append(".")
        .append("\n")
        .append("Can I do something for you?");
    }

    return parsed_explanation;
}

std::string LastTaskParser::detailed_visitor_explanation() {
    std::string parsed_explanation;

    parsed_explanation.append("Dear visitor,\n");
    parsed_explanation.append("I've just completed the task you gave me earlier which was").append(convert_task_name_to_explanation(_last_task.name)).append(".")
    .append("\n")
    .append("Can I help you with something else?");

    return parsed_explanation;
}

std::string LastTaskParser::general_visitor_explanation() {
    std::string parsed_explanation;

    parsed_explanation
    .append("Dear Visitor,\n")
    .append("I'm sorry, but I am not allowed to provide this information.")
    .append("\n")
    .append("May I help in another way?");

    return parsed_explanation;
}
