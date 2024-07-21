#include "ros/ros.h"
#include "parser/abstract_parser.h"

AbstractParser::AbstractParser(uint16_t uid, int16_t role) : _uid(uid), _role(role) { }

std::string AbstractParser::convert_task_name_to_explanation(const std::string& task_name) {
    std::cout << task_name;
    std::string return_value;
    if (task_name == "CheckPatient") {
        return_value.append("checking the status of a patient");
    } else if (task_name == "CleanRoom") {
        return_value.append("cleaning the floor");
    } else if (task_name == "EscortPerson" ) {
        return_value.append("helping a person to get to a certain place");
    } else if (task_name == "IntroductionTask") {
        return_value.append("introducing myself to new person");
    } else if (task_name == "SimpleTask") {
        return_value.append("doing something simple");
    } else if (task_name == "IdleTask") {
        return_value.append("not doing anything, because there is nothing todo");
    } else if(task_name == "None") {
        return_value.append("nothing. This task is null.");
    } else {
        return_value.append("nothing, because there is some Error in converting the task_name to a meaningful explanation");
    }

    return return_value;
}

std::string AbstractParser::convert_role_id_to_name(const int16_t role) {
    switch (role) {
        case 0: return "Visitor";
        case 1: return "Patient";
        case 2: return "Medical-Professional";
        default: return "Unknown";
    }
}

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
