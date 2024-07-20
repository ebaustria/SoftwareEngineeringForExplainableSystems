#include "parser/abstract_parser.h"

AbstractParser::AbstractParser(hospital_msgs::Person& explainee) : _explainee(explainee) { }

std::string AbstractParser::build_explanation() {
    setup();
    if (_explainee.role == Role::medical_professional) {
        return build_doctor_explanation();
    }
    if (_explainee.role == Role::patient) {
        return build_patient_explanation();
    }
    return build_visitor_explanation();
}
