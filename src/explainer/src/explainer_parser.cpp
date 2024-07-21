#include "ros/ros.h"
#include "core/knowledge_base.h"
#include "hospital_msgs/RawExplanation.h"
#include "hospital_msgs/GetParsedExplanation.h"
#include "hospital_msgs/GetRawExplanation.h"
#include "hospital_msgs/GetExplainee.h"

using hospital_msgs::GetRawExplanation;
using hospital_msgs::GetParsedExplanation;
using hospital_msgs::GetExplainee;
typedef GetParsedExplanation::Request ParsedExpRequest;
typedef GetParsedExplanation::Response ParsedExpResponse;

hospital_msgs::Person fetch_explainee(const int uid, ros::ServiceClient& get_explainee_client) {
    hospital_msgs::Person fetched_explainee;
    hospital_msgs::GetExplainee get_explainee;
    get_explainee.request.uid = uid;
    
    if (get_explainee_client.call(get_explainee)) {
        fetched_explainee = get_explainee.response.explainee;
    }

    return fetched_explainee;
}

static std::string convert_task_name_to_explanation(const std::string& task_name) {
    std::cout << task_name;
    std::string return_value;
    if (task_name == "CheckPatient") {
        return_value.append("checking the status of a patient");
    } else if (task_name == "CleanRoom") {
        return_value.append("cleaning the floor");
    } else if (task_name == "EscortPerson" ) {
        return_value.append("helping a person to get to a certain place");
    } else if (task_name == "IntroductionTask") {
        return_value.append("introducing myself to new person");
    } else if (task_name == "SimpleTask") {
        return_value.append("doing something simple");
    } else if (task_name == "IdleTask") {
        return_value.append("not doing anything, because there is nothing todo");
    } else {
        return_value.append("nothing, because there is some Error in converting the task_name to a meaningful explanation");
    }

    return return_value;
}

std::string parse_current_task_request(hospital_msgs::RawExplanation& raw_explanation, const int uid, ros::ServiceClient& get_explainee_client) {
    std::string parsed_explanation;
    hospital_msgs::CurrentTask current_task = raw_explanation.current_task;
    // TODO Should we allow requests from people not saved in knowledge base?
    hospital_msgs::Person fetched_explainee = fetch_explainee(uid, get_explainee_client);

    int role = fetched_explainee.role;
    bool matching_id = fetched_explainee.id == current_task.assigner.id;

    if (role == Role::medical_professional) {
        // Doctor, Nurse
        parsed_explanation
        .append("Currently I'm ").append(convert_task_name_to_explanation(current_task.name)).append(". This was requested by ");
        if(!matching_id) {
            parsed_explanation.append("the ").append(std::to_string(current_task.assigner.role)).append(" with ID: ").append("" + fetched_explainee.id);
        }else {
            parsed_explanation.append("you.");
        }

        parsed_explanation
        .append("\n")
        .append("Therefore you can find me here: ")
        .append("\n")
        .append("X-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.x))
        .append("\n")
        .append("Y-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.y))
        .append("\n")
        .append("Z-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.z));
    } else if (role == Role::patient) {
        parsed_explanation.append("Dear patient, ")
        .append("\n");

        if (matching_id) {
            // Detailed explanation
            parsed_explanation.append("I'm currently ").append(convert_task_name_to_explanation(current_task.name)).append(".");
            parsed_explanation.append("Therefore you can find me here: ")
            .append("\n")
            .append("X-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.x))
            .append("\n")
            .append("Y-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.y))
            .append("\n")
            .append("Z-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.z));

        } else {
            // Vague explanation
            // Patient
            parsed_explanation
            .append("Dear Patient, ")
            .append("currently I am ").append(convert_task_name_to_explanation(current_task.name));
        }

        parsed_explanation
        .append("\n")
        .append("Do you need anything else?");
    } else {
        parsed_explanation
        .append("Dear Visitor, ")
        .append("\n");

        if (matching_id) {
            // Detailed explanation
            parsed_explanation.append("currently I'm going for ").append(convert_task_name_to_explanation(current_task.name)).append(".")
            .append("\n")
            .append("If you need help in any other way, you can find me here: ")
            .append("X-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.x))
            .append("\n")
            .append("Y-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.y))
            .append("\n")
            .append("Z-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.z))
            .append("\n")
            .append("Just ask me or a supervisor!");

        } else {
            // Vague explanation
            // Visitor, Default in case of unknown permission type
            parsed_explanation
            .append("I'm sorry, but I am not allowed to provide this information.")
            .append("\n")
            .append("May I help in another way? You can also ask the supervisor.");
        }
    }

    return parsed_explanation;
}

std::string parse_next_task_request(hospital_msgs::RawExplanation& raw_explanation, const int uid, ros::ServiceClient& get_explainee_client) {
    std::string parsed_explanation;
    hospital_msgs::NextTask next_task = raw_explanation.next_task;
    hospital_msgs::Person fetched_explainee = fetch_explainee(uid, get_explainee_client);
    int role = fetched_explainee.role;
    bool matching_id = fetched_explainee.id == next_task.assigner.id;

    if (role == Role::medical_professional) {
        // Doctor, Nurse
        parsed_explanation
        .append("The next thing I will do is: ").append(convert_task_name_to_explanation(next_task.name)).append(" which was requested by")
        .append("\n");
        if(!matching_id) {
            parsed_explanation.append("the ").append("" + fetched_explainee.role).append(" with ID: ").append("" + fetched_explainee.id);
        }else {
            parsed_explanation.append("you.");
        }
        parsed_explanation.append("\n");
        parsed_explanation.append("Are there any other things I can do to assist you?");
    } else if (role == Role::patient) {
        parsed_explanation
            .append("Dear Patient, ")
        .append("\n");
        if (matching_id) {
            // Detailed explanation
            parsed_explanation.append("the next thing I will do is ").append(convert_task_name_to_explanation(next_task.name)).append(" which you requested earlier.")
            .append("\n")
            .append("Do you wish to abort it or may I do anything else?");
        } else {
            // Vague explanation
            // Patient
            parsed_explanation
            .append("the next thing I will do is: ").append(next_task.name)
            .append("\n")
            .append("Can I help you with something else?");
        }
    } else {
        parsed_explanation
            .append("Dear Visitor, ")
            .append("\n");
        if (matching_id) {
            // Detailed explanation
            parsed_explanation.append("currently I'm going after your task: ").append(convert_task_name_to_explanation(next_task.name)).append(".")
            .append("\n")
            .append("If you need help in any other way, just ask me or a supervisor!");
        } else {
            // Vague explanation
            // Visitor, Default in case of unknown permission type
            parsed_explanation
            .append("I'm sorry, but I am not allowed to provide this information.")
            .append("\n")
            .append("May I help in another way?");
        }
    }

    return parsed_explanation;
}

std::string parse_last_task_request(hospital_msgs::RawExplanation& raw_explanation, const int uid, ros::ServiceClient& get_explainee_client) {
    std::string parsed_explanation;
    hospital_msgs::LastTask last_task = raw_explanation.last_task;
    hospital_msgs::Person fetched_explainee = fetch_explainee(uid, get_explainee_client);
    int role = fetched_explainee.role;
    bool matching_id = fetched_explainee.id == last_task.assigner.id;

    if (role == Role::medical_professional) {
        // Doctor, Nurse
        parsed_explanation
        .append("The last thing I did was ").append(convert_task_name_to_explanation(last_task.name)).append(".")
        .append("\n")
        .append("It was requested by ");

        if(!matching_id) {
            parsed_explanation.append("the ").append("" + fetched_explainee.role).append(" with ID: ").append("" + fetched_explainee.id);
        }else {
            parsed_explanation.append("you.");
        }

        parsed_explanation
        .append("\n")
        .append("Are there any problems?");
    } else if (role == Role::patient) {
        parsed_explanation
        .append("Dear Patient, ")
        .append("\n");
        if (matching_id) {
            // Detailed explanation
            parsed_explanation.append("I've just completed the task you gave me earlier which was ").append(convert_task_name_to_explanation(last_task.name)).append(".")
            .append("\n")
            .append("Do you want me to do anything else?");
        } else {
            // Vague explanation
            // Patient
           parsed_explanation
            .append("the last thing I did was ").append(convert_task_name_to_explanation(last_task.name))
            .append("\n")
            .append("Can I help you with something else?");
        }
    } else {
        parsed_explanation
            .append("Dear Visitor, ")
            .append("\n");
        if (matching_id) {
            // Detailed explanation
            parsed_explanation.append("I've just completed the task you gave me earlier which was").append(convert_task_name_to_explanation(last_task.name)).append(".")
            .append("\n")
            .append("Can I help you with something else?");
        } else {
            // Vague explanation
            // Visitor, Default in case of unknown permission type
            parsed_explanation
            .append("I'm sorry, but I am not allowed to provide this information.")
            .append("\n")
            .append("May I help in another way?");
        }
    }

    return parsed_explanation;
}

std::string parse_current_subtask(hospital_msgs::RawExplanation &raw_explanation, int uid, ros::ServiceClient& get_explainee_client) {
    std::string parsed_explanation;
    hospital_msgs::CurrentTask current_task = raw_explanation.current_task;
    hospital_msgs::Subtask subtask = raw_explanation.subtask;
    geometry_msgs::PoseStamped current_pose = raw_explanation.current_pose;
    hospital_msgs::Person fetched_explainee = fetch_explainee(uid, get_explainee_client);
    int role = fetched_explainee.role;
    bool matching_id = fetched_explainee.id == current_task.assigner.id;

    if (role == Role::medical_professional) {
        // Doctor, Nurse
        parsed_explanation
        .append("Currently I'm ").append(convert_task_name_to_explanation(current_task.name)).append(" which was requested by ");
        if(!matching_id) {
            parsed_explanation.append("the ").append("" + fetched_explainee.role).append(" with ID: ").append("" + fetched_explainee.id);
        }else {
            parsed_explanation.append("you.");
        }
        parsed_explanation
        .append(" and to fulfill it I have the subgoal: ").append(subtask.name).append(" with ")
        .append("\n")
        .append("ID: ").append(std::to_string(subtask.uid)).append(" and ")
        .append("\n")
        .append("Path: ").append(subtask.path).append(" and ")
        .append("\n")
        .append("Type: ").append(std::to_string(subtask.type)).append(".")
        .append("\n")
        .append("If you need anything, this is my current location: ")
        .append("\n")
        .append("X-Coord: " + std::to_string(current_pose.pose.position.x))
        .append("\n")
        .append("Y-Coord: " + std::to_string(current_pose.pose.position.y))
        .append("\n")
        .append("Z-Coord: " + std::to_string(current_pose.pose.position.z));

    } else if (role == Role::patient) {
        parsed_explanation
        .append("Dear Patient, ")
        .append("\n");
        if (matching_id) {
            // Detailed explanation
            parsed_explanation
            .append("the current thing I do is ").append(convert_task_name_to_explanation(current_task.name)).append(" which you requested earlier.")
            .append("\n")
            .append("Therefore the current Subtask I'm working on is: ").append(subtask.name).append(".")
            .append("\n")
            .append("If you need anything, this is my current location: ")
            .append("\n")
            .append("X-Coord: " + std::to_string(current_pose.pose.position.x))
            .append("\n")
            .append("Y-Coord: " + std::to_string(current_pose.pose.position.y))
            .append("\n")
            .append("Z-Coord: " + std::to_string(current_pose.pose.position.z))
            .append("\n")
            .append("Don't hesitate to ask!");

        } else {
            // Vague explanation
            // Patient
            parsed_explanation
            .append("I am ").append(convert_task_name_to_explanation(current_task.name)).append(" right now and therefore")
            .append("\n")
            .append("I am doing the subtask: ").append(subtask.name);
        }

    } else {
        parsed_explanation
            .append("Dear Visitor, ")
            .append("\n");
        if (matching_id) {
            // Detailed explanation
            parsed_explanation
            .append("I'm ").append(current_task.name).append(" right now.")
            .append("\n")
            .append("Therefore the current Subtask I'm working on is: ").append(subtask.name).append(".")
            .append("\n")
            .append("If you need anything, this is my current location: ")
            .append("\n")
            .append("X-Coord: " + std::to_string(current_pose.pose.position.x))
            .append("\n")
            .append("Y-Coord: " + std::to_string(current_pose.pose.position.y))
            .append("\n")
            .append("Z-Coord: " + std::to_string(current_pose.pose.position.z))
            .append("\n")
            .append("Just ask me!");
        } else {
            // Visitor, Default in case of unknown permission type
            // Vague explanation
            parsed_explanation
            .append("I'm sorry, but I am not allowed to provide this information.")
            .append("\n")
            .append("May I help in another way?");
        }
    }

    return parsed_explanation;
}

// TODO Fix this method
std::string parse_cause_of_failure_request(hospital_msgs::RawExplanation &raw_explanation, int uid, ros::ServiceClient& get_explainee_client) {
    std::string parsed_explanation;
    hospital_msgs::Person fetched_explainee = fetch_explainee(uid, get_explainee_client);
    int role = fetched_explainee.role;

    if (role == Role::medical_professional) {
        // Doctor, Nurse
        if (raw_explanation.failure_reason.empty()) {
            parsed_explanation
            .append("No failure has been registered yet");

        } else {
            parsed_explanation
            .append("The most recent reason for failure is as follows: ")
            .append(raw_explanation.failure_reason).append(".");
        }

    } else if (role == Role::patient) {
        // Patient
        if (raw_explanation.failure_reason.empty()) {
            parsed_explanation
            .append("Dear Patient, ")
            .append("\n")
            .append("No failure has been registered yet.")
            .append("\n")
            .append("Do you want something else?");

        } else {
            parsed_explanation
            .append("Dear Patient, ")
            .append("I'm sorry to inform you that the task failed.")
            .append("\n")
            .append("This is likely because of the following Reason: ")
            .append("\n")
            .append(raw_explanation.failure_reason).append(".")
            .append("\n")
            .append("A nurse is already informed and will take care of the problem.")
            .append("\n")
            .append("Can I help you with something else?");
        }

    } else {
        // Visitor, Default in case of unknown permission type
        parsed_explanation
        .append("Dear Visitor, ")
        .append("\n")
        .append("I'm sorry, but I am not allowed to provide this information.")
        .append("\n")
        .append("May I help in another way?");
    }

    return parsed_explanation;
}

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

    hospital_msgs::RawExplanation raw_explanation = get_raw_explanation.response.explanation;

    // Parsing
    switch(req.request_type) {
        case 0:
            res.parsed_explanation = parse_current_task_request(raw_explanation, req.uid, get_explainee_client);
            break;
        case 1:
            res.parsed_explanation = parse_last_task_request(raw_explanation, req.uid, get_explainee_client);
            break;
        case 2:
            res.parsed_explanation = parse_next_task_request(raw_explanation, req.uid, get_explainee_client);
            break;
        case 3:
            res.parsed_explanation = parse_current_subtask(raw_explanation, req.uid, get_explainee_client);
        break;
        case 5:
            // TODO: 4 not implemented!
            res.parsed_explanation = parse_cause_of_failure_request(raw_explanation, req.uid, get_explainee_client);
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
