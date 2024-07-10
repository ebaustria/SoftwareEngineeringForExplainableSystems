#include "parser/explainer_parser.h"

std::string ExplainerParser::parse_current_task_request(hospital_msgs::RawExplanation& raw_explanation, const uint8_t permission_type) {
    std::string parsed_explanation;

    if (permission_type == 0) {
        // Doctor, Nurse
        parsed_explanation
        .append("Currently I am doing the task: ").append(raw_explanation.current_task)
        .append("\n")
        .append("For that purpose my current position is: ")
        .append("\n")
        .append("X-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.x))
        .append("\n")
        .append("Y-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.y))
        .append("\n")
        .append("Z-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.z));

    } else if (permission_type == 1) {
        // Patient
        parsed_explanation
        .append("Dear Patient, ")
        .append("currently I am doing the task: ").append(raw_explanation.current_task)
        .append("\n")
        .append("Do you need anything else?");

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

std::string ExplainerParser::parse_next_task_request(hospital_msgs::RawExplanation& raw_explanation, const uint8_t permission_type) {
    std::string parsed_explanation;

    if (permission_type == 0) {
        // Doctor, Nurse
        parsed_explanation
        .append("The next task will be: ").append(raw_explanation.current_task)
        .append("\n")
        .append("Are there any other things I can do to assist you?");

    } else if (permission_type == 1) {
        // Patient
        parsed_explanation
        .append("Dear Patient, ")
        .append("the next thing I will do is: ").append(raw_explanation.current_task)
        .append("\n")
        .append("Can I help you with something else?");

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

std::string ExplainerParser::parse_last_task_request(hospital_msgs::RawExplanation& raw_explanation, const uint8_t permission_type) {
    std::string parsed_explanation;

    if (permission_type == 0) {
        // Doctor, Nurse
        parsed_explanation
        .append("The last task I did was: ").append(raw_explanation.current_task)
        .append("\n")
        .append("Are there any problems?");

    } else if (permission_type == 1) {
        // Patient
        parsed_explanation
        .append("Dear Patient, ")
        .append("the last thing I did was: ").append(raw_explanation.current_task)
        .append("\n")
        .append("Can I help you with something else?");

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

std::string ExplainerParser::parse_current_subtask(hospital_msgs::RawExplanation &raw_explanation, uint8_t permission_type) {
    std::string parsed_explanation;

    if (permission_type == 0) {
        // Doctor, Nurse
        parsed_explanation
        .append("I'm currently doing the task: ").append(raw_explanation.current_task)
        .append(" and to fulfill it I have the subgoal: ").append(raw_explanation.subtask.name).append(" with ")
        .append("\n")
        .append("ID: ").append(std::to_string(raw_explanation.subtask.uid)).append(" and ")
        .append("\n")
        .append("Path: ").append(raw_explanation.subtask.path).append(" and ")
        .append("\n")
        .append("Type: ").append(std::to_string(raw_explanation.subtask.type)).append(".")
        .append("If you need anything, this is my current location: ")
        .append("X-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.x))
        .append("\n")
        .append("Y-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.y))
        .append("\n")
        .append("Z-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.z));

    } else if (permission_type == 1) {
        // Patient
        parsed_explanation
        .append("Dear Patient, ")
        .append("to fulfill my current task: ").append(raw_explanation.current_task).append(", ")
        .append("\n")
        .append("I am currently doing: ").append(raw_explanation.subtask.name);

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
