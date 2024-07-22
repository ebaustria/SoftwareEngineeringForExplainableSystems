#ifndef CURRENT_TASK_REASON_PARSER_H
#define CURRENT_TASK_REASON_PARSER_H

#include <string>

#include "current_task_parser.h"
#include "parser/abstract_parser.h"

class CurrentTaskReasonParser : public AbstractParser {
private:
    void setup() override;
    std::string build_doctor_explanation() override;
    virtual std::string detailed_patient_explanation() override;
    virtual std::string general_patient_explanation() override;
    virtual std::string detailed_visitor_explanation() override;
    virtual std::string general_visitor_explanation() override;

    RawExpPtr _raw_explanation;

    std::vector<hospital_msgs::NextTask> _enqueued_tasks;
    std::vector<hospital_msgs::NextTask> _enqueued_assigner_tasks;
    int _tasks_remaining_until_first_assigner_task = 0;
public:
    CurrentTaskReasonParser(uint16_t uid, int16_t role, RawExpPtr& raw_explanation);
};

#endif //CURRENT_TASK_REASON_PARSER_H