#ifndef RAW_EXPLANATION_SERVER_H
#define RAW_EXPLANATION_SERVER_H

#include <ros/node_handle.h>
#include <task/abstract_task.h>
#include "knowledge_base/kb_types.h"
#include "knowledge_base/knowledge_base.h"
#include "scheduler/priority_scheduler.h"

#include "hospital_msgs/GetRawExplanation.h"
#include "hospital_msgs/RawExplanation.h"
#include "hospital_msgs/FailedTask.h"

class RawExplanationServer {
private:
    ros::NodeHandle _node_handle;
    ros::ServiceServer _raw_explanation_server;

    PriorityScheduler* _priority_scheduler;

    /**
     * Handles the incoming request by the explainer server.
     * @param req Request message
     * @param res Response message
     * @return true if the message was handled correctly
     * @return false, otherwise
     */
    bool handle_request(hospital_msgs::GetRawExplanation::Request &req, hospital_msgs::GetRawExplanation::Response &res);
    PersonSharedPtr current_assigner();
    hospital_msgs::FailedTask failed_task_msg();
    hospital_msgs::CurrentTask current_task_msg();
    hospital_msgs::LastTask last_task_msg();
    hospital_msgs::NextTask next_task_msg();
    std::vector<hospital_msgs::NextTask> next_assigner_tasks();

public:
    RawExplanationServer(PriorityScheduler* priority_scheduler);
};

#endif //RAW_EXPLANATION_SERVER_H
