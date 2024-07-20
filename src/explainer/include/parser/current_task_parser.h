#ifndef CURRENT_TASK_PARSER_H
#define CURRENT_TASK_PARSER_H

#include <string>
#include "hospital_msgs/RawExplanation.h"
#include "parser/abstract_parser.h"

class CurrentTaskParser : public AbstractParser {
private:
    void setup() override;
    std::string build_doctor_explanation() override;
    virtual std::string detailed_patient_explanation() override;
    virtual std::string general_patient_explanation() override;
    virtual std::string detailed_visitor_explanation() override;
    virtual std::string general_visitor_explanation() override;

    hospital_msgs::RawExplanation _raw_explanation;
public:
    CurrentTaskParser(hospital_msgs::Person& explainee, hospital_msgs::RawExplanation& raw_explanation);
};

#endif //CURRENT_TASK_PARSER_H