#ifndef SUBTASK_PARSER_H
#define SUBTASK_PARSER_H

#include <string>
#include "hospital_msgs/RawExplanation.h"
#include "parser/abstract_parser.h"

class SubtaskParser : public AbstractParser {
private:
    void setup() override;
    std::string build_doctor_explanation() override;
    virtual std::string detailed_patient_explanation() override;
    virtual std::string general_patient_explanation() override;
    virtual std::string detailed_visitor_explanation() override;
    virtual std::string general_visitor_explanation() override;

    hospital_msgs::RawExplanation _raw_explanation;
public:
    SubtaskParser(hospital_msgs::Person& explainee, hospital_msgs::RawExplanation& raw_explanation);
};

#endif //SUBTASK_PARSER_H