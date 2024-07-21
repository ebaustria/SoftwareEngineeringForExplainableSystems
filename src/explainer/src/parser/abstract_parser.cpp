#include "ros/ros.h"
#include "parser/abstract_parser.h"

AbstractParser::AbstractParser(uint16_t uid, int16_t role) : _uid(uid), _role(role) { }

std::string AbstractParser::build_explanation() {
    setup();
    if (_role == Role::medical_professional) {
        return build_doctor_explanation();
    }
    if (_role == Role::patient) {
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
