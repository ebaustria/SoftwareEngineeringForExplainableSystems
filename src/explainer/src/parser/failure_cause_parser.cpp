#include "parser/failure_cause_parser.h"

// TODO Fill with life
FailureCauseParser::FailureCauseParser(hospital_msgs::Person& explainee, hospital_msgs::RawExplanation& raw_explanation) : AbstractParser(_explainee), _raw_explanation(raw_explanation) {
    // _matching_id = _explainee.id == _raw_explanation.current_task.assigner.id;
}

void FailureCauseParser::setup() {

}

std::string FailureCauseParser::build_doctor_explanation() {
    std::string parsed_explanation;

    return parsed_explanation;
}

std::string FailureCauseParser::build_patient_explanation() {
    std::string parsed_explanation;

    return parsed_explanation;
}

std::string FailureCauseParser::build_visitor_explanation() {
    std::string parsed_explanation;

    return parsed_explanation;
}
