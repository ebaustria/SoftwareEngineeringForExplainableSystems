#ifndef ABSTRACT_PARSER_H
#define ABSTRACT_PARSER_H

#include <string>
#include "hospital_msgs/Person.h"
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
    hospital_msgs::Person _explainee;
public:
    AbstractParser() = delete;
    AbstractParser(hospital_msgs::Person& explainee);

    std::string build_explanation();
};

#endif //ABSTRACT_PARSER_H