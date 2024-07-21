#ifndef CURRENT_TASK_REASON_PARSER_H
#define CURRENT_TASK_REASON_PARSER_H

#include <string>
#include "hospital_msgs/RawExplanation.h"
#include "parser/abstract_parser.h"

class CurrentTaskReasonParser : public AbstractParser {
private:
    void setup() override;
    std::string build_doctor_explanation() override;
    virtual std::string detailed_patient_explanation() override;
    virtual std::string general_patient_explanation() override;
    virtual std::string detailed_visitor_explanation() override;
    virtual std::string general_visitor_explanation() override;

    hospital_msgs::RawExplanation _raw_explanation;
public:
    CurrentTaskReasonParser(uint16_t uid, int16_t role, hospital_msgs::RawExplanation& raw_explanation);
};

#endif //CURRENT_TASK_REASON_PARSER_H