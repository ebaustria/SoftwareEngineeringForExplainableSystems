#ifndef EXPLAINERPARSER_H
#define EXPLAINERPARSER_H
#include <string>
#include "parser/json.hpp"

class ExplainerParser {

private:

public:
    ExplainerParser() = default;

    static nlohmann::json parse_current_task_request(nlohmann::json& hospital_explainer_response, uint8_t permission_type);

    static nlohmann::json parse_last_task_request(nlohmann::json& hospital_explainer_response, uint8_t permission_type);

    static nlohmann::json parse_next_task_request(nlohmann::json& hospital_explainer_response, uint8_t permission_type);

};



#endif //EXPLAINERPARSER_H
