#ifndef EXPLAINERPARSER_H
#define EXPLAINERPARSER_H
#include "core/json.hpp"
#include "hospital_msgs/RawExplanation.h"

class ExplainerParser {

private:

public:
    ExplainerParser() = default;

    static nlohmann::json parse_current_task_request(hospital_msgs::RawExplanation& raw_explanation, uint8_t permission_type);

    static nlohmann::json parse_last_task_request(hospital_msgs::RawExplanation& raw_explanation, uint8_t permission_type);

    static nlohmann::json parse_next_task_request(hospital_msgs::RawExplanation& raw_explanation, uint8_t permission_type);

};



#endif //EXPLAINERPARSER_H
