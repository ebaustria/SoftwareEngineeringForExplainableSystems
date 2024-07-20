#ifndef FAILURE_CAUSE_PARSER_H
#define FAILURE_CAUSE_PARSER_H

#include <string>
#include "hospital_msgs/RawExplanation.h"
#include "parser/abstract_parser.h"

class FailureCauseParser : public AbstractParser {
private:
    void setup() override;
    std::string build_doctor_explanation() override;
    virtual std::string detailed_patient_explanation() override;
    virtual std::string general_patient_explanation() override;
    virtual std::string detailed_visitor_explanation() override;
    virtual std::string general_visitor_explanation() override;
    std::string no_failure_patient_explanation();
    std::string no_failure_visitor_explanation();

    hospital_msgs::RawExplanation _raw_explanation;
    hospital_msgs::FailedTask _failed_task;
public:
    FailureCauseParser(hospital_msgs::Person& explainee, hospital_msgs::RawExplanation& raw_explanation);
};

#endif //FAILURE_CAUSE_PARSER_H