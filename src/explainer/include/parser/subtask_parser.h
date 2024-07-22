#ifndef SUBTASK_PARSER_H
#define SUBTASK_PARSER_H

#include <string>
#include "parser/abstract_parser.h"

class SubtaskParser : public AbstractParser {
private:
    void setup() override;
    std::string build_doctor_explanation() override;
    virtual std::string detailed_patient_explanation() override;
    virtual std::string general_patient_explanation() override;
    virtual std::string detailed_visitor_explanation() override;
    virtual std::string general_visitor_explanation() override;

    RawExpPtr _raw_explanation;
public:
    SubtaskParser(uint16_t uid, int16_t role, RawExpPtr& raw_explanation);
};

#endif //SUBTASK_PARSER_H