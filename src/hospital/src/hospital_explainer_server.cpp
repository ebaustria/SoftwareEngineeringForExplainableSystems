#include "server/hospital_server.h"
#include "ros/ros.h"

int main(int argc, char **argv) {
    ROS_INFO("Initializing hospital explainer server ...");
    ros::init(argc, argv, "hospital_explainer_server");

    HospitalServer hospital_server;

    hospital_server.start_listening();

    return 0;
}
