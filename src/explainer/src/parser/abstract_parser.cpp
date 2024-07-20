#include "parser/abstract_parser.h"

AbstractParser::AbstractParser(hospital_msgs::Person& explainee) : _explainee(explainee) { }

std::string AbstractParser::build_explanation() {
    setup();
    if (_explainee.role == Role::medical_professional) {
        return build_doctor_explanation();
    }
    if (_explainee.role == Role::patient) {
        if (_matching_id) {
            return detailed_patient_explanation();
        }
        return general_patient_explanation();
    }
    if (_matching_id) {
        return detailed_visitor_explanation();
    }
    return general_visitor_explanation();
}
