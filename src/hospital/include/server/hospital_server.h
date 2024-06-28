#ifndef HOSPITALSERVER_H
#define HOSPITALSERVER_H

#include <ros/node_handle.h>

#include "explainer_srvs/explainer_hospital_service.h"

class HospitalServer {
private:
    ros::NodeHandle node_handle_server;
    ros::ServiceServer hospital_server;

public:
    HospitalServer() = default;

    /**
     * Handles the incoming request by the explainer server.
     * @param req Request message
     * @param res Response message
     * @return true if the message was handled correctly
     * @return false, otherwise
     */
    bool handle_request(explainer_srvs::explainer_hospital_service::Request &req, explainer_srvs::explainer_hospital_service::Response &res);

    /**
    * Creates the service and starts listening for incoming requests.
    */
    void start_listening();
};

#endif //HOSPITALSERVER_H
