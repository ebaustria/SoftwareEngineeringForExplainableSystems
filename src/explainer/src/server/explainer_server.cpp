#include "server/explainer_server.h"

#include <parser/explainer_parser.h>

#include "ros/ros.h"

ExplainerServer::ExplainerServer() {
   explainer_client = node_handle_client.serviceClient<hospital_msgs::GetRawExplanation>("explainer_hospital_service");
}

void ExplainerServer::start_listening() {
    explainer_server = node_handle_server.advertiseService("user_explainer_service", &ExplainerServer::handle_request, this);
    ros::spin();
}

bool ExplainerServer::handle_request(hospital_msgs::GetParsedExplanation::Request &req, hospital_msgs::GetParsedExplanation::Response &res) {
    ROS_INFO("The following request was sent by the user: ");
    ROS_INFO("Request_Type: %i", req.request_type);
    ROS_INFO("Permission_Type: %i", req.permission_type);
    ROS_INFO("Waiting for a reponse from hospital_server...");

    hospital_msgs::GetParsedExplanation user_explainer_request;
    user_explainer_request.request = req;

    hospital_msgs::GetRawExplanation explainer_hospital_response = send_request(user_explainer_request);


    // ROS_INFO("Response-Data: ");
    // std::cout << explainer_hospital_response.response.response_data << std::endl;
    // ROS_INFO("Success: %i", explainer_hospital_response.response.success);
    hospital_msgs::RawExplanation raw_explanation = explainer_hospital_response.response.explanation;
    nlohmann::json parsed_explanation;

    // Parsing
    switch(req.request_type) {
        case 0:
            parsed_explanation = ExplainerParser::parse_current_task_request(raw_explanation, req.permission_type);
            break;
        case 1:
            parsed_explanation = ExplainerParser::parse_last_task_request(raw_explanation, req.permission_type);
            break;
        case 2:
            parsed_explanation = ExplainerParser::parse_next_task_request(raw_explanation, req.permission_type);
            break;
        default:
            std::cerr << "An error occured during parsing the response of the hospital server! The given request-type does not exist!" << std::endl;
            return false;
    }

    res.parsed_explanation = parsed_explanation.dump();

    return true;
}

hospital_msgs::GetRawExplanation ExplainerServer::send_request(hospital_msgs::GetParsedExplanation user_explainer_request) {
    hospital_msgs::GetRawExplanation explainer_hospital_request;
    std_msgs::Empty empty_msg;
    explainer_hospital_request.request.request = empty_msg;
    if(explainer_client.call(explainer_hospital_request)) {
        ROS_INFO("Request successfull! Response-Data: ");
        // std::cout << explainer_hospital_request.response.response_data << std::endl;
    }else {
        ROS_ERROR("Failed to retrieve valid response data from hospital server during explainer and hospital communication!");
    }
    return explainer_hospital_request;
}






