#ifndef JSON_SERIALIZER_H
#define JSON_SERIALIZER_H
#include <string>
#include <task/abstract_task.h>
#include "core/json.hpp"
#include "tuple"

class HospitalJSONSerializer {

private:

public:
    static nlohmann::json serialize_current_task_request(AbstractTask* current_task, NodeStatus status);

    // static std::tuple<AbstractTask*, NodeStatus> deserialize_current_task_request(nlohmann::json json_data);

    static nlohmann::json serialize_last_task_request(AbstractTask* last_task, NodeStatus status);

    // static std::tuple<AbstractTask*, NodeStatus> deserialize_last_task_request(nlohmann::json json_data);

    static nlohmann::json serialize_next_task_request(AbstractTask* next_task);

    // static std::tuple<AbstractTask*, NodeStatus> deserialize_next_task_request(nlohmann::json json_data);

};

#endif //JSON_SERIALIZER_H
