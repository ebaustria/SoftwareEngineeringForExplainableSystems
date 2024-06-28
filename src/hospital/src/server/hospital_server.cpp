#include "server/hospital_server.h"

bool HospitalServer::handle_request(explainer_srvs::explainer_hospital_service::Request &req, explainer_srvs::explainer_hospital_service::Response &res) {
    ROS_INFO("The following request was sent by the explainer server: ");
    ROS_INFO("Request_Type: %i", req.data.request_type);

    if (const int8_t request_type = req.data.request_type; request_type == 0) {
        // TODO: Get current task
        res.data.response_data = "{name: TestTask2, status: RUNNING}";
        res.data.success = true;
    } else if(request_type == 1) {
        // TODO: Get last task from history
        res.data.response_data = "{name: TestTask1, status: FINISHED, nodestatus: SUCCESS}";
        res.data.success = true;
    } else {
        // No valid request_type
        res.data.success = false;
        return false;
    }

    return true;
}

void HospitalServer::start_listening() {
    hospital_server = node_handle_server.advertiseService("explainer_hospital_service", &HospitalServer::handle_request, this);
    ros::spin();
}


