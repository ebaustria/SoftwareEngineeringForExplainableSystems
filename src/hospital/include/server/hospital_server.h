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
    ros::NodeHandle _node_handle;
    ros::ServiceServer hospital_server;

    PriorityScheduler* _priority_scheduler;

    /**
     * Handles the incoming request by the explainer server.
     * @param req Request message
     * @param res Response message
     * @return true if the message was handled correctly
     * @return false, otherwise
     */
    bool handle_request(hospital_msgs::GetRawExplanation::Request &req, hospital_msgs::GetRawExplanation::Response &res);
    Person* current_assigner();
    hospital_msgs::CurrentTask current_task_msg();
    hospital_msgs::LastTask last_task_msg();
    hospital_msgs::NextTask next_task_msg();
    Role derive_role(Person* person);

public:
    HospitalServer(PriorityScheduler* priority_scheduler);
};

#endif //HOSPITALSERVER_H
