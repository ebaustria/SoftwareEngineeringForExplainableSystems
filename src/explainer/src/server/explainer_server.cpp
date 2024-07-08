#include "server/explainer_server.h"

#include <parser/explainer_parser.h>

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


    ROS_INFO("Response-Data: ");
    std::cout << explainer_hospital_response.response.data.response_data << std::endl;
    ROS_INFO("Success: %i", explainer_hospital_response.response.data.success);

    if(!explainer_hospital_response.response.data.success) {
        res.data.success = false;
        return false;
    }

    res.data.success = true;

    // Parsing
    nlohmann::json response_data_as_json = nlohmann::json::parse(explainer_hospital_response.response.data.response_data);
    switch(req.data.request_type) {
        case 0:
            ExplainerParser::parse_current_task_request(response_data_as_json, req.data.permission_type);
            break;
        case 1:
            ExplainerParser::parse_last_task_request(response_data_as_json, req.data.permission_type);
            break;
        case 2:
            ExplainerParser::parse_next_task_request(response_data_as_json, req.data.permission_type);
            break;
        default:
            std::cerr << "An error occured during parsing the response of the hospital server! The given request-type does not exist!" << std::endl;
            return false;
    }

    res.data.response_data = response_data_as_json.dump();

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






