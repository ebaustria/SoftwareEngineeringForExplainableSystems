#ifndef NEXT_TASK_PARSER_H
#define NEXT_TASK_PARSER_H

#include <string>
#include "hospital_msgs/RawExplanation.h"
#include "hospital_msgs/CurrentTask.h"
#include "abstract_parser.h"

class NextTaskParser : public AbstractParser {
private:
    void setup() override;
    std::string build_doctor_explanation() override;
    std::string build_patient_explanation() override;
    std::string build_visitor_explanation() override;

    hospital_msgs::NextTask _next_task;
public:
    NextTaskParser(hospital_msgs::Person& explainee, hospital_msgs::NextTask& next_task);
};

#endif //NEXT_TASK_PARSER_H