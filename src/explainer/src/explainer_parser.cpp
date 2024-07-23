#include <memory>
#include "ros/ros.h"
#include "knowledge_base/knowledge_base.h"
#include "parser/current_task_parser.h"
#include "parser/last_task_parser.h"
#include "parser/next_task_parser.h"
#include "parser/subtask_parser.h"
#include "parser/failure_cause_parser.h"
#include "parser/current_task_reason_parser.h"
#include "hospital_msgs/RawExplanation.h"
#include "hospital_msgs/GetParsedExplanation.h"
#include "hospital_msgs/GetRawExplanation.h"
#include "hospital_msgs/GetExplainee.h"

using hospital_msgs::GetRawExplanation;
using hospital_msgs::GetParsedExplanation;
using hospital_msgs::GetExplainee;
typedef GetParsedExplanation::Request ParsedExpRequest;
typedef GetParsedExplanation::Response ParsedExpResponse;

hospital_msgs::Person fetch_explainee(const uint16_t uid, ros::ServiceClient& get_explainee_client) {
    hospital_msgs::Person fetched_explainee;
    hospital_msgs::GetExplainee get_explainee;
    get_explainee.request.uid = uid;
    
    ROS_INFO("[EXPLAINER_PARSER] Fetching explainee data from knowledge base");
    if (get_explainee_client.call(get_explainee)) {
        fetched_explainee = get_explainee.response.explainee;
        ROS_INFO("[EXPLAINER_PARSER] Successfully fetched explainee data for person with ID %i and role %i", fetched_explainee.uid, fetched_explainee.role);
    } else {
        ROS_ERROR("[EXPLAINER_PARSER] An error occurred while trying to fetch the explainee data!");
    }

    return fetched_explainee;
}

void send_raw_explanation_request(ros::ServiceClient& raw_explanation_client, RawExpPtr& raw_explanation) {
    GetRawExplanation get_raw_explanation;
    std_msgs::Empty empty_msg;
    get_raw_explanation.request.request = empty_msg;

    if (raw_explanation_client.call(get_raw_explanation)) {
        ROS_INFO("[EXPLAINER_PARSER] Request for raw explanation data was successful!");
        raw_explanation = std::make_shared<hospital_msgs::RawExplanation>(get_raw_explanation.response.explanation);
    } else {
        ROS_ERROR("[EXPLAINER_PARSER] Failed to retrieve valid response data from raw explanation server!");
    }
}

bool handle_request(ParsedExpRequest &req, ParsedExpResponse &res, ros::ServiceClient& raw_explanation_client, ros::ServiceClient& get_explainee_client, RawExpPtr& raw_explanation) {
    ROS_INFO("[EXPLAINER_PARSER] The following request was sent by the user: ");
    ROS_INFO("[EXPLAINER_PARSER] Request_Type: %i", req.request_type);
    ROS_INFO("[EXPLAINER_PARSER] User ID: %i", req.uid);
    ROS_INFO("[EXPLAINER_PARSER] Waiting for a reponse from hospital_server...");

    send_raw_explanation_request(raw_explanation_client, raw_explanation);
    // TODO Should we allow requests from people not saved in knowledge base?
    hospital_msgs::Person explainee = fetch_explainee(req.uid, get_explainee_client);

    uint16_t uid = explainee.uid;
    int16_t role = explainee.role;

    CurrentTaskParser current_task_parser(uid, role, raw_explanation);
    LastTaskParser last_task_parser(uid, role, raw_explanation);
    NextTaskParser next_task_parser(uid, role, raw_explanation->next_task);
    SubtaskParser subtask_parser(uid, role, raw_explanation);
    CurrentTaskReasonParser current_task_reason_parser(uid, role, raw_explanation);
    FailureCauseParser failure_cause_parser(uid, role, raw_explanation);

    // Parsing
    switch(req.request_type) {
        case 0:
            res.parsed_explanation = current_task_parser.build_explanation();
            break;
        case 1:
            res.parsed_explanation = last_task_parser.build_explanation();
            break;
        case 2:
            res.parsed_explanation = next_task_parser.build_explanation();
            break;
        case 3:
            res.parsed_explanation = subtask_parser.build_explanation();
        break;
        case 4:
            res.parsed_explanation = current_task_reason_parser.build_explanation();
            break;
        case 5:
            res.parsed_explanation = failure_cause_parser.build_explanation();
        break;
        default:
            ROS_ERROR("[EXPLAINER_PARSER] An error occured during parsing the response of the hospital server! The given request type does not exist!");
            return false;
    }

    return true;
}

void check_shutdown(ros::ServiceClient& raw_explanation_client, ros::ServiceClient& get_explainee_client) {
    if (!raw_explanation_client.exists() || !get_explainee_client.exists()) {
        ROS_WARN("[EXPLAINER_PARSER] Raw explanation server and/or get explainee server have shut down and can no longer be reached. Shutting down.");
        ros::shutdown();
    }
}

int main(int argc, char **argv) {
    ROS_INFO("[EXPLAINER_PARSER] Initializing explainer parser...");
    ros::init(argc, argv, "explainer_parser");
    ros::NodeHandle nh;
    RawExpPtr raw_explanation = std::make_shared<hospital_msgs::RawExplanation>();
    ros::ServiceClient raw_explanation_client = nh.serviceClient<GetRawExplanation>("raw_explanation_service");
    raw_explanation_client.waitForExistence();
    ros::ServiceClient get_explainee_client = nh.serviceClient<GetExplainee>("get_explainee_service");
    get_explainee_client.waitForExistence();
    ros::ServiceServer parsed_explanation_server = nh.advertiseService<ParsedExpRequest, ParsedExpResponse>(
        "parsed_explanation_service",
        boost::bind(handle_request, _1, _2, raw_explanation_client, get_explainee_client, raw_explanation)
    );
    ros::Timer timer = nh.createTimer(ros::Duration(0.5), boost::bind(check_shutdown, raw_explanation_client, get_explainee_client));

    ros::spin();

    return 0;
}
