#ifndef HOSPITALSERVER_H
#define HOSPITALSERVER_H

#include <ros/node_handle.h>
#include <task/abstract_task.h>

#include "explainer_srvs/explainer_hospital_service.h"

class HospitalServer {
private:
    ros::NodeHandle node_handle_server;
    ros::ServiceServer hospital_server;

    AbstractTask* current_task = nullptr;
    NodeStatus* current_task_status = nullptr;
    PriorityScheduler* priority_scheduler = nullptr;

    /**
     * Handles the incoming request by the explainer server.
     * @param req Request message
     * @param res Response message
     * @return true if the message was handled correctly
     * @return false, otherwise
     */
    bool handle_request(explainer_srvs::explainer_hospital_service::Request &req, explainer_srvs::explainer_hospital_service::Response &res);

public:
    HospitalServer();

    void set_parameters(AbstractTask* current_task, NodeStatus* status);
};

#endif //HOSPITALSERVER_H
