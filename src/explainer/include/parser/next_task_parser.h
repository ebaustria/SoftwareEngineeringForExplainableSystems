#ifndef NEXT_TASK_PARSER_H
#define NEXT_TASK_PARSER_H

#include <string>
#include "hospital_msgs/NextTask.h"
#include "parser/abstract_parser.h"

class NextTaskParser : public AbstractParser {
private:
    void setup() override;
    std::string build_doctor_explanation() override;
    virtual std::string detailed_patient_explanation() override;
    virtual std::string general_patient_explanation() override;
    virtual std::string detailed_visitor_explanation() override;
    virtual std::string general_visitor_explanation() override;

    hospital_msgs::NextTask _next_task;
public:
    NextTaskParser(uint16_t uid, int16_t role, hospital_msgs::NextTask& next_task);
};

#endif //NEXT_TASK_PARSER_H