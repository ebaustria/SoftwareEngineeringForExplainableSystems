#include "parser/last_task_parser.h"

LastTaskParser::LastTaskParser(hospital_msgs::Person& explainee, hospital_msgs::LastTask& last_task) : AbstractParser(_explainee), _last_task(last_task) {
    _matching_id = _explainee.id == _last_task.assigner.id;
}

void LastTaskParser::setup() {

}

std::string LastTaskParser::build_doctor_explanation() {
    std::string parsed_explanation;

    parsed_explanation
    .append("The last task I did was: ").append(_last_task.name)
    .append("\n")
    .append("Are there any problems?");

    return parsed_explanation;
}

std::string LastTaskParser::build_patient_explanation() {
    std::string parsed_explanation;

    if (_matching_id) {
        // Detailed explanation
    } else {
        // Vague explanation
        parsed_explanation
        .append("Dear Patient, ")
        .append("the last thing I did was: ").append(_last_task.name)
        .append("\n")
        .append("Can I help you with something else?");
    }

    return parsed_explanation;
}

std::string LastTaskParser::build_visitor_explanation() {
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
