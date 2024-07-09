#include "server/explainer_server.h"

#include "ros/ros.h"

int main(int argc, char **argv) {
    ROS_INFO("Initializing server ...");
    ros::init(argc, argv, "explainer");

    ExplainerServer explainer_server;

    explainer_server.start_listening();

    return 0;
}

// After running the node you can type:
// rosservice list
// to show all services and make a call to the service:
// rosservice call /parsed_explanation_service "{msg: {success: false}}"
// The format of the parameter is yaml!