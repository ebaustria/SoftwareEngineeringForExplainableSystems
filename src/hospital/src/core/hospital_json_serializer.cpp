#include "core/hospital_json_serializer.h"

nlohmann::json HospitalJSONSerializer::serialize_current_task_request(AbstractTask *current_task, const NodeStatus status) {
    nlohmann::json return_value;

    return_value["name"] = current_task->name();
    return_value["status"] = toStr(status);
    return return_value;
}

nlohmann::json HospitalJSONSerializer::serialize_last_task_request(AbstractTask *last_task, NodeStatus status) {
    nlohmann::json return_value;

    return_value["name"] = last_task->name();
    return_value["status"] = toStr(status);
    return return_value;
}

nlohmann::json HospitalJSONSerializer::serialize_next_task_request(AbstractTask *next_task) {
    nlohmann::json return_value;

    return_value["name"] = next_task->name();
    return return_value;
}
