#include "parser/current_task_reason_parser.h"

CurrentTaskReasonParser::CurrentTaskReasonParser(uint16_t uid, int16_t role, hospital_msgs::RawExplanation& raw_explanation) : AbstractParser(uid, role), _raw_explanation(raw_explanation) {
    hospital_msgs::CurrentTask current_task = _raw_explanation.current_task;
    _enqueued_tasks = _raw_explanation.assigner_tasks;
    CurrentTaskReasonParser::setup();

    _matching_id = !_enqueued_assigner_tasks.empty();
}

void CurrentTaskReasonParser::setup() {
    bool count_tasks = true;
    for(const hospital_msgs::NextTask& task : _enqueued_tasks) {
        if(task.assigner.uid == _uid) {
            _enqueued_assigner_tasks.push_back(task);
            count_tasks = false;
        }
        if(count_tasks) {
            _tasks_remaining_until_first_assigner_task++;
        }
    }
}

std::string CurrentTaskReasonParser::build_doctor_explanation() {
    std::string parsed_explanation;
    hospital_msgs::CurrentTask current_task = _raw_explanation.current_task;

    parsed_explanation
    .append("Currently I'm ").append(convert_task_name_to_explanation(current_task.name)).append(". This was requested by ");

    if (_uid != current_task.assigner.uid) {
        parsed_explanation.append("the ").append(convert_role_id_to_name(current_task.assigner.role)).append(" with ID: ").append(std::to_string(current_task.assigner.uid));
    } else {
        parsed_explanation.append("you.");
    }

    parsed_explanation
    .append("\n")
    .append("Therefore you can find me here: ")
    .append("\n")
    .append("X-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.x))
    .append("\n")
    .append("Y-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.y))
    .append("\n")
    .append("Z-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.z));

    parsed_explanation
    .append("\n")
    .append("Right now there are in total ").append(std::to_string(_enqueued_tasks.size())).append(" enqueued tasks.")
    .append("\n");

    if(!_matching_id) {
        parsed_explanation.append("There are no tasks enqueued by you.")
        .append("\n");
    } else {
        parsed_explanation.append(std::to_string(_enqueued_assigner_tasks.size()))
                .append( " of the enqueud tasks are requested by you.")
                .append("\n");

        if(_tasks_remaining_until_first_assigner_task == 0) {
            parsed_explanation.append("Your first requested task in the queue will be executed next.")
            .append("\n");
        } else {
            parsed_explanation.append("There are ").append(std::to_string(_tasks_remaining_until_first_assigner_task)).append(" tasks ahead of your next enqueued task.")
            .append("\n");
        }

        parsed_explanation.append("The following tasks were requested by you: ")
        .append("\n");

        for(const hospital_msgs::NextTask& task : _enqueued_assigner_tasks) {
            parsed_explanation.append(task.name)
            .append("\n");
        }
    }

    return parsed_explanation;
}

std::string CurrentTaskReasonParser::detailed_patient_explanation() {
    std::string parsed_explanation;
    hospital_msgs::CurrentTask current_task = _raw_explanation.current_task;

    parsed_explanation.append("Dear Patient,\n");
    parsed_explanation.append("I'm currently ").append(convert_task_name_to_explanation(current_task.name)).append(".");
    parsed_explanation.append("Therefore you can find me here: ")
    .append("\n")
    .append("X-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.x))
    .append("\n")
    .append("Y-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.y))
    .append("\n")
    .append("Z-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.z));

    parsed_explanation.append("There are currently ").append(std::to_string(_enqueued_assigner_tasks.size())).append(" enqueued tasks which were requested by you.")
    .append("\n");

    if(_tasks_remaining_until_first_assigner_task == 0) {
        parsed_explanation.append("Your first requested task in the queue will be executed next.")
        .append("\n");
    } else {
        parsed_explanation.append("I have to execute another ").append(std::to_string(_tasks_remaining_until_first_assigner_task)).append(" tasks before your next task will be executed.")
        .append("\n");
    }

    parsed_explanation.append("In total I will do the following for you: ");
    for(hospital_msgs::NextTask task : _enqueued_assigner_tasks) {
        parsed_explanation.append(task.name)
        .append("\n");
    }

    parsed_explanation
    .append("Let me know if I can do anything else for you!");

    return parsed_explanation;
}

std::string CurrentTaskReasonParser::general_patient_explanation() {
    std::string parsed_explanation;
    hospital_msgs::CurrentTask current_task = _raw_explanation.current_task;

    parsed_explanation.append("Dear Patient, ")
    .append("\n")
    .append("I am not aware of any requested tasks by you.")
    .append("\n");

    parsed_explanation
    .append("Let me know if I can do anything for you!");

    return parsed_explanation;
}

std::string CurrentTaskReasonParser::detailed_visitor_explanation() {
    std::string parsed_explanation;
    hospital_msgs::CurrentTask current_task = _raw_explanation.current_task;

    parsed_explanation.append("Dear Visitor,\n");

    if(_uid != current_task.assigner.uid) {
        parsed_explanation.append("currently I'm going for ").append(convert_task_name_to_explanation(_raw_explanation.current_task.name)).append(".")
        .append("\n")
        .append("If you need help in any other way, you can find me here: ")
        .append("X-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.x))
        .append("\n")
        .append("Y-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.y))
        .append("\n")
        .append("Z-Coord: " + std::to_string(_raw_explanation.current_pose.pose.position.z))
        .append("\n");
    }

    parsed_explanation.append(std::to_string(_enqueued_assigner_tasks.size())).append(" tasks requested by you are enqueued.")
    .append("\n");

    if(_tasks_remaining_until_first_assigner_task == 0) {
        parsed_explanation.append("Your first requested task in the queue will be executed next.")
        .append("\n");
    } else {
        parsed_explanation.append("There are ").append(std::to_string(_tasks_remaining_until_first_assigner_task)).append(" tasks ahead of your next task.")
        .append("\n");
    }

    parsed_explanation.append("You wanted me to do the following: ")
    .append("\n");
    for(hospital_msgs::NextTask task : _enqueued_assigner_tasks) {
        parsed_explanation.append(task.name)
        .append("\n");
    }

    parsed_explanation.append("You can ask me anytime or the supervisor!");

    return parsed_explanation;
}

std::string CurrentTaskReasonParser::general_visitor_explanation() {
    std::string parsed_explanation;

    parsed_explanation.append("Dear Visitor, ")
    .append("\n")
    .append("I'm doing the current task because it was assigned to me. ")
    .append("\n")
    .append("At the moment there is no task which was requested by you.")
    .append("\n")
    .append("If I can help you in any way, please don't hesitate to ask!");

    return parsed_explanation;
}
