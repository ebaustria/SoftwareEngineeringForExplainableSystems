#ifndef HOSPITALSERVER_H
#define HOSPITALSERVER_H

#include <ros/node_handle.h>
#include <task/abstract_task.h>
#include "core/knowledge_base.h"
#include "scheduler/priority_scheduler.h"

#include "hospital_msgs/GetRawExplanation.h"
#include "hospital_msgs/RawExplanation.h"

class HospitalServer {
private:
    ros::NodeHandle node_handle_server;
    ros::ServiceServer hospital_server;

    AbstractTask* current_task = nullptr;
    NodeStatus* current_task_status = nullptr;
    PriorityScheduler* _priority_scheduler;

    /**
     * Handles the incoming request by the explainer server.
     * @param req Request message
     * @param res Response message
     * @return true if the message was handled correctly
     * @return false, otherwise
     */
    bool handle_request(hospital_msgs::GetRawExplanation::Request &req, hospital_msgs::GetRawExplanation::Response &res);

public:
    HospitalServer(PriorityScheduler* priority_scheduler);

    void set_parameters(AbstractTask* current_task, NodeStatus* status);
};

#endif //HOSPITALSERVER_H
