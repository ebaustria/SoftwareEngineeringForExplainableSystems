#include "parser/current_task_reason_parser.h"

CurrentTaskReasonParser::CurrentTaskReasonParser(uint16_t uid, int16_t role, hospital_msgs::RawExplanation& raw_explanation) : AbstractParser(uid, role), _raw_explanation(raw_explanation) {
    hospital_msgs::CurrentTask current_task = _raw_explanation.current_task;
    _matching_id = _uid == current_task.assigner.uid;
}

void CurrentTaskReasonParser::setup() {

}

std::string CurrentTaskReasonParser::build_doctor_explanation() {
    std::string parsed_explanation;

    return parsed_explanation;
}

std::string CurrentTaskReasonParser::detailed_patient_explanation() {
    std::string parsed_explanation;

    return parsed_explanation;
}

std::string CurrentTaskReasonParser::general_patient_explanation() {
    std::string parsed_explanation;
    hospital_msgs::CurrentTask current_task = _raw_explanation.current_task;

    return parsed_explanation;
}

std::string CurrentTaskReasonParser::detailed_visitor_explanation() {
    std::string parsed_explanation;

    return parsed_explanation;
}

std::string CurrentTaskReasonParser::general_visitor_explanation() {
    std::string parsed_explanation;

    return parsed_explanation;
}
