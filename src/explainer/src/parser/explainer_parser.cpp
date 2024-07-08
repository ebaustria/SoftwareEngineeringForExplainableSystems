#include "parser/explainer_parser.h"

nlohmann::json ExplainerParser::parse_current_task_request(nlohmann::json& hospital_explainer_response, const uint8_t permission_type) {

    switch (permission_type) {
        case 0:
            // Doctor
                break;
        case 1:
            // Nurse
                break;
        default:
            // Visitor / Default
                hospital_explainer_response["name"] = "I'm sorry, but I am not allowed to provide these information. \n May I help you in any other way?";
                break;
    }

    return hospital_explainer_response;
}

nlohmann::json ExplainerParser::parse_last_task_request(nlohmann::json &hospital_explainer_response, const uint8_t permission_type) {
    switch (permission_type) {
        case 0:
            // Doctor
                break;
        case 1:
            // Nurse
                hospital_explainer_response["name"] = "Please ask the Senior Physician to access these information!";
                break;
        default:
            // Visitor / Default
                hospital_explainer_response["name"] = "I'm sorry, but I am not allowed to provide these information. \n May I help you in any other way?";
        break;
    }

    return hospital_explainer_response;
}

nlohmann::json ExplainerParser::parse_next_task_request(nlohmann::json &hospital_explainer_response, const uint8_t permission_type) {
    switch (permission_type) {
        case 0:
            // Doctor
                break;
        case 1:
            // Nurse
                hospital_explainer_response["name"] = "Please ask the Senior Physician to access these information!";
                break;
        default:
            // Visitor / Default
                hospital_explainer_response["name"] = "I'm sorry, but I am not allowed to provide these information. \n May I help you in any other way?";
                break;
    }

    return hospital_explainer_response;
}



