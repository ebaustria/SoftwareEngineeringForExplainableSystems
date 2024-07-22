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
#include "hospital_msgs/FailedTask.h"

using hospital_msgs::GetRawExplanation;
using hospital_msgs::GetParsedExplanation;
using hospital_msgs::GetExplainee;
using hospital_msgs::FailedTask;
typedef GetParsedExplanation::Request ParsedExpRequest;
typedef GetParsedExplanation::Response ParsedExpResponse;

hospital_msgs::Person fetch_explainee(const uint16_t uid, ros::ServiceClient& get_explainee_client) {
    hospital_msgs::Person fetched_explainee;
    hospital_msgs::GetExplainee get_explainee;
    get_explainee.request.uid = uid;
    
    ROS_INFO("Fetching explainee data from knowledge base");
    if (get_explainee_client.call(get_explainee)) {
        fetched_explainee = get_explainee.response.explainee;
        ROS_INFO("Successfully fetched explainee data for person with ID %i and role %i", fetched_explainee.uid, fetched_explainee.role);
    } else {
        ROS_ERROR("An error occurred while trying to fetch the explainee data!");
    }

    return fetched_explainee;
}

/*
std::string parse_cause_of_behavior(hospital_msgs::RawExplanation& raw_explanation, const int uid, ros::ServiceClient& get_explainee_client) {
    std::string parsed_explanation;
    std::vector<hospital_msgs::NextTask> next_tasks = raw_explanation.assigner_tasks;
    std::vector<hospital_msgs::NextTask> assigners_next_tasks;
    hospital_msgs::Person fetched_explainee = fetch_explainee(uid, get_explainee_client);
    int role = fetched_explainee.role;

    for(const hospital_msgs::NextTask& task : next_tasks) {
        if(task.assigner.uid == fetched_explainee.uid) {
            assigners_next_tasks.push_back(task);
        }
    }

    if(role == Role::medical_professional) {
        parsed_explanation.append(parse_current_task_request(raw_explanation, uid, get_explainee_client));
        parsed_explanation
        .append("\n")
        .append("Right now there are in total ").append(std::to_string(next_tasks.size())).append(" enqueued tasks.")
        .append("\n");

        if(assigners_next_tasks.empty()) {
            parsed_explanation.append("There are no tasks enqueued by you.")
            .append("\n");
        } else {
            parsed_explanation.append(std::to_string(assigners_next_tasks.size()))
            .append( " of the enqueud tasks are requested by you which are the following: ")
            .append("\n");

            for(hospital_msgs::NextTask task : assigners_next_tasks) {
                parsed_explanation.append(task.name)
                .append("\n");
            }
        }
    } else if(role == Role::patient) {
        parsed_explanation.append(parse_current_task_request(raw_explanation, uid, get_explainee_client));

        if(!assigners_next_tasks.empty()) {
            parsed_explanation.append("There are currently ").append(std::to_string(assigners_next_tasks.size())).append(" eqneued tasks which where requested by you.")
            .append("\n")
            .append("I will do the following for you: ");
            for(hospital_msgs::NextTask task : assigners_next_tasks) {
                parsed_explanation.append(task.name)
                .append("\n");
            }
        } else {
          parsed_explanation.append("I am not aware of tasks requested by you.")
            .append("\n");
        }

        parsed_explanation
        .append("Let me know if I can do anything else for you!");

    } else {
        parsed_explanation.append("Dear Visitor, ")
        .append("\n");

        if (assigners_next_tasks.empty()) {
            parsed_explanation.append("I'm doing the current task because it was assigned to me.")
            .append("\n");
        } else {
            parsed_explanation.append("There are ").append(std::to_string(assigners_next_tasks.size())).append(" tasks requested by you.")
            .append("\n")
            .append("You wanted me to do the following: ")
            .append("\n");
            for(hospital_msgs::NextTask task : assigners_next_tasks) {
                parsed_explanation.append(task.name)
                .append("\n");
            }
        }
        parsed_explanation.append("May I do anything else for you?");
    }

    return parsed_explanation;
}
*/

GetRawExplanation send_raw_explanation_request(ros::ServiceClient& raw_explanation_client) {
    GetRawExplanation get_raw_explanation;
    std_msgs::Empty empty_msg;
    get_raw_explanation.request.request = empty_msg;
    if(raw_explanation_client.call(get_raw_explanation)) {
        ROS_INFO("Request successfull! Response-Data: ");
    }else {
        ROS_ERROR("Failed to retrieve valid response data from hospital server during explainer and hospital communication!");
    }
    return get_raw_explanation;
}

bool handle_request(ParsedExpRequest &req, ParsedExpResponse &res, ros::ServiceClient& raw_explanation_client, ros::ServiceClient& get_explainee_client) {
    ROS_INFO("The following request was sent by the user: ");
    ROS_INFO("Request_Type: %i", req.request_type);
    ROS_INFO("User ID: %i", req.uid);
    ROS_INFO("Waiting for a reponse from hospital_server...");

    GetRawExplanation get_raw_explanation = send_raw_explanation_request(raw_explanation_client);
    // TODO Should we allow requests from people not saved in knowledge base?
    hospital_msgs::Person explainee = fetch_explainee(req.uid, get_explainee_client);
    hospital_msgs::RawExplanation raw_explanation = get_raw_explanation.response.explanation;

    uint16_t uid = explainee.uid;
    int16_t role = explainee.role;

    CurrentTaskParser current_task_parser(uid, role, raw_explanation);
    LastTaskParser last_task_parser(uid, role, raw_explanation);
    NextTaskParser next_task_parser(uid, role, raw_explanation.next_task);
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
            std::cerr << "An error occured during parsing the response of the hospital server! The given request-type does not exist!" << std::endl;
            return false;
    }

    return true;
}

int main(int argc, char **argv) {
    ROS_INFO("Initializing explainer parser...");
    ros::init(argc, argv, "explainer_parser");
    ros::NodeHandle nh;
    ros::ServiceClient raw_explanation_client = nh.serviceClient<GetRawExplanation>("raw_explanation_service");
    raw_explanation_client.waitForExistence();
    ros::ServiceClient get_explainee_client = nh.serviceClient<GetExplainee>("get_explainee_service");
    get_explainee_client.waitForExistence();
    ros::ServiceServer parsed_explanation_server = nh.advertiseService<ParsedExpRequest, ParsedExpResponse>("parsed_explanation_service", boost::bind(handle_request, _1, _2, raw_explanation_client, get_explainee_client));

    ros::spin();

    return 0;
}
