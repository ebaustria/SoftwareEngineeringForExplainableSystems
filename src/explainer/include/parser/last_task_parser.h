#ifndef LAST_TASK_PARSER_H
#define LAST_TASK_PARSER_H

#include <string>
#include "hospital_msgs/LastTask.h"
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
public:
    LastTaskParser(hospital_msgs::Person& explainee, hospital_msgs::LastTask& last_task);
};

#endif //LAST_TASK_PARSER_H