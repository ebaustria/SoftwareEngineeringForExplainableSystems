#ifndef EXPLAINERSERVER_H
#define EXPLAINERSERVER_H

#include <ros/node_handle.h>

#include "hospital_msgs/GetParsedExplanation.h"
#include "hospital_msgs/GetRawExplanation.h"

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
    bool handle_request(hospital_msgs::GetParsedExplanation::Request &req, hospital_msgs::GetParsedExplanation::Response &res);

    /**
     * Sends the request to the hospital_server
     * @return a raw_explanation_service object containing the state of the request
     */
    hospital_msgs::GetRawExplanation send_request();

    /**
    * Creates the service and starts listening for incoming requests.
    */
    void start_listening();

};



#endif //EXPLAINERSERVER_H
