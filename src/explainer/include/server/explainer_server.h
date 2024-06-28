#ifndef EXPLAINERSERVER_H
#define EXPLAINERSERVER_H

#include <ros/node_handle.h>

#include "explainer_srvs/user_explainer_service.h"
#include "explainer_srvs/explainer_hospital_service.h"

class ExplainerServer {

private:
    ros::NodeHandle node_handle_server;
    ros::ServiceServer explainer_server;

    ros::NodeHandle node_handle_client;
    ros::ServiceClient explainer_client;

public:
    ExplainerServer();

    /**
     * Handles the incoming user request.
     * @param req Request message
     * @param res Response message
     * @return true if the message was handled correctly
     * @return false, otherwise
     */
    bool handle_request(explainer_srvs::user_explainer_service::Request &req, explainer_srvs::user_explainer_service::Response &res);

    /**
     * Sends the request to the hospital_server
     * @param user_explainer_request The request sent by the user
     * @return an explainer_hospital_service object containing the state of the request
     */
    explainer_srvs::explainer_hospital_service send_request(explainer_srvs::user_explainer_service user_explainer_request);

    /**
    * Creates the service and starts listening for incoming requests.
    */
    void start_listening();

};



#endif //EXPLAINERSERVER_H
