#ifndef LAST_TASK_PARSER_H
#define LAST_TASK_PARSER_H

#include <string>
#include "hospital_msgs/RawExplanation.h"
#include "hospital_msgs/CurrentTask.h"
#include "abstract_parser.h"

class LastTaskParser : public AbstractParser {
private:
    void setup() override;
    std::string build_doctor_explanation() override;
    std::string build_patient_explanation() override;
    std::string build_visitor_explanation() override;

    hospital_msgs::LastTask _last_task;
public:
    LastTaskParser(hospital_msgs::Person& explainee, hospital_msgs::LastTask& last_task);
};

#endif //LAST_TASK_PARSER_H