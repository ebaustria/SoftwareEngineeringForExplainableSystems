#include "server/explainer_server.h"
#include "ros/ros.h"

ExplainerServer::ExplainerServer() {
   explainer_client = node_handle_client.serviceClient<explainer_srvs::explainer_hospital_service>("explainer_hospital_service");
}

void ExplainerServer::start_listening() {
    explainer_server = node_handle_server.advertiseService("user_explainer_service", &ExplainerServer::handle_request, this);
    ros::spin();
}

bool ExplainerServer::handle_request(explainer_srvs::user_explainer_service::Request &req, explainer_srvs::user_explainer_service::Response &res) {
    ROS_INFO("The following request was sent by the user: ");
    ROS_INFO("Request_Type: %i", req.data.request_type);
    ROS_INFO("Permission_Type: %i", req.data.permission_type);
    ROS_INFO("Waiting for a reponse from hospital_server...");

    explainer_srvs::user_explainer_service user_explainer_request;
    user_explainer_request.request = req;

    explainer_srvs::explainer_hospital_service explainer_hospital_response = send_request(user_explainer_request);

    ROS_INFO("Hospital_Server answered!");
    ROS_INFO("Response-Data: ");
    std::cout << explainer_hospital_response.response.data.response_data << std::endl;
    ROS_INFO("Success: %i", explainer_hospital_response.response.data.success);

    if(!explainer_hospital_response.response.data.success) {
        res.data.success = false;
        return false;
    }

    res.data.success = true;

    if (req.data.request_type == 0) {
        if(req.data.permission_type == 0) {
           res.data.response_data = explainer_hospital_response.response.data.response_data;
        } else if (req.data.permission_type == 1) {
            res.data.response_data = "This is nurse response!";
        } else {
            res.data.response_data = "This is default / visitor response!";
        }

    } else if(req.data.request_type == 1) {
        if(req.data.permission_type == 0) {
            res.data.response_data = explainer_hospital_response.response.data.response_data;
        } else if (req.data.permission_type == 1) {
            res.data.response_data = "I am not allowed to tell what my last task was to a nurse!";
        } else {
            res.data.response_data = "I'm sorry, I may not tell you that. Can I help you in any other way?";
        }
    } else {
        res.data.response_data = "Ther was an error: This request_type is unknown!";
    }

    return true;
}

explainer_srvs::explainer_hospital_service ExplainerServer::send_request(explainer_srvs::user_explainer_service user_explainer_request) {
    explainer_srvs::explainer_hospital_service explainer_hospital_request;
    explainer_hospital_request.request.data.request_type = user_explainer_request.request.data.request_type;
    if(explainer_client.call(explainer_hospital_request)) {
        ROS_INFO("Request successfull! Response-Data: ");
        std::cout << explainer_hospital_request.response.data << std::endl;
    }else {
        ROS_INFO("Failed to retrieve valid response data from hospital server during explainer and hospital communication!");
    }
    return explainer_hospital_request;
}






