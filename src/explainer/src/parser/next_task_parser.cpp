#include "parser/next_task_parser.h"

NextTaskParser::NextTaskParser(hospital_msgs::Person& explainee, hospital_msgs::NextTask& next_task) : AbstractParser(_explainee), _next_task(next_task) {
    _matching_id = _explainee.id == _next_task.assigner.id;
}

void NextTaskParser::setup() {

}

std::string NextTaskParser::build_doctor_explanation() {
    std::string parsed_explanation;

    parsed_explanation
    .append("The next task will be: ").append(_next_task.name)
    .append("\n")
    .append("Are there any other things I can do to assist you?");

    return parsed_explanation;
}

std::string NextTaskParser::build_patient_explanation() {
    std::string parsed_explanation;

    if (_matching_id) {
        // Detailed explanation
    } else {
        // Vague explanation
        parsed_explanation
        .append("Dear Patient, ")
        .append("the next thing I will do is: ").append(_next_task.name)
        .append("\n")
        .append("Can I help you with something else?");
    }

    return parsed_explanation;
}

std::string NextTaskParser::build_visitor_explanation() {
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
