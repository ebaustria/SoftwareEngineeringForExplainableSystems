#ifndef CURRENT_TASK_PARSER_H
#define CURRENT_TASK_PARSER_H

#include <string>
#include "hospital_msgs/RawExplanation.h"
#include "hospital_msgs/CurrentTask.h"
#include "abstract_parser.h"

class CurrentTaskParser : public AbstractParser {
private:
    void setup() override;
    std::string build_doctor_explanation() override;
    std::string build_patient_explanation() override;
    std::string build_visitor_explanation() override;

    hospital_msgs::RawExplanation _raw_explanation;
public:
    CurrentTaskParser(hospital_msgs::Person& explainee, hospital_msgs::RawExplanation& raw_explanation);
};

#endif //CURRENT_TASK_PARSER_H