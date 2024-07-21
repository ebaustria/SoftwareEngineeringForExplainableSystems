#ifndef LAST_TASK_PARSER_H
#define LAST_TASK_PARSER_H

#include <string>
#include "hospital_msgs/RawExplanation.h"
#include "parser/abstract_parser.h"

class LastTaskParser : public AbstractParser {
private:
    void setup() override;
    std::string build_doctor_explanation() override;
    virtual std::string detailed_patient_explanation() override;
    virtual std::string general_patient_explanation() override;
    virtual std::string detailed_visitor_explanation() override;
    virtual std::string general_visitor_explanation() override;

    hospital_msgs::LastTask _last_task;
    hospital_msgs::CurrentTask _current_task;
public:
    LastTaskParser(uint16_t uid, int16_t role, hospital_msgs::RawExplanation& raw_explanation);
};

#endif //LAST_TASK_PARSER_H