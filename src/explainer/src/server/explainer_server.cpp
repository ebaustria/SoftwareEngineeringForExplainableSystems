#include "server/explainer_server.h"

#include <parser/explainer_parser.h>

#include "ros/ros.h"

ExplainerServer::ExplainerServer() {
   explainer_client = node_handle_client.serviceClient<hospital_msgs::GetRawExplanation>("raw_explanation_service");
}

void ExplainerServer::start_listening() {
    explainer_server = node_handle_server.advertiseService("parsed_explanation_service", &ExplainerServer::handle_request, this);
    ros::spin();
}

bool ExplainerServer::handle_request(hospital_msgs::GetParsedExplanation::Request &req, hospital_msgs::GetParsedExplanation::Response &res) {
    ROS_INFO("The following request was sent by the user: ");
    ROS_INFO("Request_Type: %i", req.request_type);
    ROS_INFO("Permission_Type: %i", req.permission_type);
    ROS_INFO("Waiting for a reponse from hospital_server...");

    hospital_msgs::GetRawExplanation get_raw_explanation = send_request();

    hospital_msgs::RawExplanation raw_explanation = get_raw_explanation.response.explanation;

    // Parsing
    switch(req.request_type) {
        case 0:
            res.parsed_explanation = ExplainerParser::parse_current_task_request(raw_explanation, req.permission_type);
            break;
        case 1:
            res.parsed_explanation = ExplainerParser::parse_last_task_request(raw_explanation, req.permission_type);
            break;
        case 2:
            res.parsed_explanation = ExplainerParser::parse_next_task_request(raw_explanation, req.permission_type);
            break;
        case 3:
            res.parsed_explanation = ExplainerParser::parse_current_subtask(raw_explanation, req.permission_type);
        break;
        case 5:
            // TODO: 4 not implemented!
                res.parsed_explanation = ExplainerParser::parse_cause_of_failure_request(raw_explanation, req.permission_type);
        break;
        default:
            std::cerr << "An error occured during parsing the response of the hospital server! The given request-type does not exist!" << std::endl;
            return false;
    }

    return true;
}

hospital_msgs::GetRawExplanation ExplainerServer::send_request() {
    hospital_msgs::GetRawExplanation get_raw_explanation;
    std_msgs::Empty empty_msg;
    get_raw_explanation.request.request = empty_msg;
    if(explainer_client.call(get_raw_explanation)) {
        ROS_INFO("Request successfull! Response-Data: ");
    }else {
        ROS_ERROR("Failed to retrieve valid response data from hospital server during explainer and hospital communication!");
    }
    return get_raw_explanation;
}






