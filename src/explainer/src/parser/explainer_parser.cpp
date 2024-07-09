#include "parser/explainer_parser.h"

nlohmann::json ExplainerParser::parse_current_task_request(hospital_msgs::RawExplanation& raw_explanation, const uint8_t permission_type) {
    nlohmann::json parsed_explanation;

    switch (permission_type) {
        case 0:
            // Doctor
                break;
        case 1:
            // Nurse
                break;
        default:
            // Visitor / Default
                parsed_explanation["name"] = "I'm sorry, but I am not allowed to provide these information. \n May I help you in any other way?";
                break;
    }

    return parsed_explanation;
}

nlohmann::json ExplainerParser::parse_last_task_request(hospital_msgs::RawExplanation& raw_explanation, const uint8_t permission_type) {
    nlohmann::json parsed_explanation;

    switch (permission_type) {
        case 0:
            // Doctor
                break;
        case 1:
            // Nurse
                parsed_explanation["name"] = "Please ask the Senior Physician to access these information!";
                break;
        default:
            // Visitor / Default
                parsed_explanation["name"] = "I'm sorry, but I am not allowed to provide these information. \n May I help you in any other way?";
        break;
    }

    return parsed_explanation;
}

nlohmann::json ExplainerParser::parse_next_task_request(hospital_msgs::RawExplanation& raw_explanation, const uint8_t permission_type) {
    nlohmann::json parsed_explanation;

    switch (permission_type) {
        case 0:
            // Doctor
                break;
        case 1:
            // Nurse
                parsed_explanation["name"] = "Please ask the Senior Physician to access these information!";
                break;
        default:
            // Visitor / Default
                parsed_explanation["name"] = "I'm sorry, but I am not allowed to provide these information. \n May I help you in any other way?";
                break;
    }

    return parsed_explanation;
}



