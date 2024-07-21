#ifndef ABSTRACT_PARSER_H
#define ABSTRACT_PARSER_H

#include <string>
#include "knowledge_base/knowledge_base.h"

class AbstractParser {
private:
    virtual void setup() = 0;
    virtual std::string build_doctor_explanation() = 0;
    virtual std::string detailed_patient_explanation() = 0;
    virtual std::string general_patient_explanation() = 0;
    virtual std::string detailed_visitor_explanation() = 0;
    virtual std::string general_visitor_explanation() = 0;
protected:
    bool _matching_id;
    uint16_t _uid;
    int16_t _role;
public:
    AbstractParser() = delete;
    AbstractParser(uint16_t uid, int16_t role);

    std::string build_explanation();
};

#endif //ABSTRACT_PARSER_H