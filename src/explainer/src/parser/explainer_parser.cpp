#include "parser/explainer_parser.h"

std::string ExplainerParser::parse_current_task_request(hospital_msgs::RawExplanation& raw_explanation, const uint8_t uid) {
    std::string parsed_explanation;
    hospital_msgs::CurrentTask current_task = raw_explanation.current_task;
    // TODO Should we allow requests from people not saved in knowledge base?
    Person* explainee = KnowledgeBase::find_person(uid);
    Role role = explainee->role;
    bool matching_id = explainee->id == current_task.assigner.id;

    if (role == Role::medical_professional) {
        // Doctor, Nurse
        parsed_explanation
        .append("Currently I am doing the task: ").append(raw_explanation.current_task.name)
        .append("\n")
        .append("For that purpose my current position is: ")
        .append("\n")
        .append("X-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.x))
        .append("\n")
        .append("Y-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.y))
        .append("\n")
        .append("Z-Coord: " + std::to_string(raw_explanation.current_pose.pose.position.z));
    } else if (role == Role::patient) {
        if (matching_id) {
            // Detailed explanation
        } else {
            // Vague explanation
            // Patient
            parsed_explanation
            .append("Dear Patient, ")
            .append("currently I am doing the task: ").append(raw_explanation.current_task.name)
            .append("\n")
            .append("Do you need anything else?");
        }
    } else {
        if (matching_id) {
            // Detailed explanation
        } else {
            // Vague explanation
            // Visitor, Default in case of unknown permission type
            parsed_explanation
            .append("Dear Visitor, ")
            .append("\n")
            .append("I'm sorry, but I am not allowed to provide this information.")
            .append("\n")
            .append("May I help in another way?");
        }
    }

    return parsed_explanation;
}

std::string ExplainerParser::parse_next_task_request(hospital_msgs::RawExplanation& raw_explanation, const uint8_t uid) {
    std::string parsed_explanation;
    hospital_msgs::NextTask next_task = raw_explanation.next_task;
    Person* explainee = KnowledgeBase::find_person(uid);
    Role role = explainee->role;
    bool matching_id = explainee->id == next_task.assigner.id;

    if (role == Role::medical_professional) {
        // Doctor, Nurse
        parsed_explanation
        .append("The next task will be: ").append(next_task.name)
        .append("\n")
        .append("Are there any other things I can do to assist you?");
    } else if (role == Role::patient) {
        if (matching_id) {
            // Detailed explanation
        } else {
            // Vague explanation
            // Patient
            parsed_explanation
            .append("Dear Patient, ")
            .append("the next thing I will do is: ").append(next_task.name)
            .append("\n")
            .append("Can I help you with something else?");
        }
    } else {
        if (matching_id) {
            // Detailed explanation
        } else {
            // Vague explanation
            // Visitor, Default in case of unknown permission type
            parsed_explanation
            .append("Dear Visitor, ")
            .append("\n")
            .append("I'm sorry, but I am not allowed to provide this information.")
            .append("\n")
            .append("May I help in another way?");
        }
    }

    return parsed_explanation;
}

std::string ExplainerParser::parse_last_task_request(hospital_msgs::RawExplanation& raw_explanation, const uint8_t uid) {
    std::string parsed_explanation;
    hospital_msgs::LastTask last_task = raw_explanation.last_task;
    Person* explainee = KnowledgeBase::find_person(uid);
    Role role = explainee->role;
    bool matching_id = explainee->id == last_task.assigner.id;

    if (role == Role::medical_professional) {
        // Doctor, Nurse
        parsed_explanation
        .append("The last task I did was: ").append(last_task.name)
        .append("\n")
        .append("Are there any problems?");
    } else if (role == Role::patient) {
        if (matching_id) {
            // Detailed explanation
        } else {
            // Vague explanation
            // Patient
            parsed_explanation
            .append("Dear Patient, ")
            .append("the last thing I did was: ").append(last_task.name)
            .append("\n")
            .append("Can I help you with something else?");
        }
    } else {
        if (matching_id) {
            // Detailed explanation
        } else {
            // Vague explanation
            // Visitor, Default in case of unknown permission type
            parsed_explanation
            .append("Dear Visitor, ")
            .append("\n")
            .append("I'm sorry, but I am not allowed to provide this information.")
            .append("\n")
            .append("May I help in another way?");
        }
    }

    return parsed_explanation;
}

std::string ExplainerParser::parse_current_subtask(hospital_msgs::RawExplanation &raw_explanation, uint8_t uid) {
    std::string parsed_explanation;
    hospital_msgs::CurrentTask current_task = raw_explanation.current_task;
    hospital_msgs::Subtask subtask = raw_explanation.subtask;
    geometry_msgs::PoseStamped current_pose = raw_explanation.current_pose;
    Person* explainee = KnowledgeBase::find_person(uid);
    Role role = explainee->role;

    bool matching_id = explainee->id == current_task.assigner.id;

    if (role == Role::medical_professional) {
        // Doctor, Nurse
        parsed_explanation
        .append("I'm currently doing the task: ").append(current_task.name)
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
        if (matching_id) {
            // Detailed explanation
        } else {
            // Vague explanation
            // Patient
            parsed_explanation
            .append("Dear Patient, ")
            .append("to fulfill my current task: ").append(current_task.name).append(", ")
            .append("\n")
            .append("I am currently doing: ").append(subtask.name);
        }

    } else {
        if (matching_id) {
            // Detailed explanation
        } else {
            // Visitor, Default in case of unknown permission type
            // Vague explanation
            parsed_explanation
            .append("Dear Visitor, ")
            .append("\n")
            .append("I'm sorry, but I am not allowed to provide this information.")
            .append("\n")
            .append("May I help in another way?");
        }
    }

    return parsed_explanation;
}

// TODO Fix this method
std::string ExplainerParser::parse_cause_of_failure_request(hospital_msgs::RawExplanation &raw_explanation, uint8_t uid) {
    std::string parsed_explanation;
    Person* explainee = KnowledgeBase::find_person(uid);
    Role role = explainee->role;

    if (role == Role::medical_professional) {
        // Doctor, Nurse
        if (raw_explanation.failure_reason.empty()) {
            parsed_explanation
            .append("Currently there is no failure during executing the task: ").append(raw_explanation.current_task.name);

        } else {
            parsed_explanation
            .append("The requested task: ").append(raw_explanation.current_task.name).append(" failed!")
            .append("\n")
            .append("This is probably due to the following reason: ")
            .append("\n")
            .append(raw_explanation.failure_reason).append(".")
            .append("\n")
            .append("Shall I try the task again?");
        }

    } else if (role == Role::patient) {
        // Patient
        if (raw_explanation.failure_reason.empty()) {
            parsed_explanation
            .append("Dear Patient, ")
            .append("\n")
            .append("I'm not aware of any kind of failure while executing my current task: ").append(raw_explanation.current_task.name)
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
            .append("Do you want something else?");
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
