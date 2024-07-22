#include "explainer_shell.h"

#include <hospital_msgs/GetRawExplanation.h>
#include <hospital_msgs/GetParsedExplanation.h>

ExplainerShell::ExplainerShell() {
    parsed_explanation_client = nh.serviceClient<hospital_msgs::GetParsedExplanation>("parsed_explanation_service");
    parsed_explanation_client.waitForExistence();
}

void ExplainerShell::check_for_shutdown() {
    if (!parsed_explanation_client.exists()) {
        ROS_WARN("[EXPLAINER_SHELL] Explanation parser has shut down and can no longer be reached. Shutting down...");
        ros::shutdown();
        exit(0);
    }
}

int ExplainerShell::get_request_type() {
    std::cout << "###### Ask the Tiago one of the following questions ######" << std::endl;
    std::cout << "(0) What are you doing?" << std::endl;
    std::cout << "(1) What was your last task?" << std::endl;
    std::cout << "(2) What will you do next?" << std::endl;
    std::cout << "(3) What is your current subtask?" << std::endl;
    std::cout << "(4) Why are you doing this?" << std::endl;
    std::cout << "(5) What went wrong? (in case of a failure)" << std::endl;
    std::cout << "(e) exit" << std::endl;

    int return_request_type = 0;
    bool valid_input = false;
    std::string request_type;

    while (!valid_input) {
        std::cout << "Request Type: ";
        std::getline(std::cin, request_type);

        if (request_type == "e") {
            ros::shutdown();
            exit(0);
        }

        check_for_shutdown();

        try {
            const int request_type_int = std::stoi(request_type);
            return_request_type = static_cast<int>(request_type_int);
            if(return_request_type == 0 ||
                return_request_type == 1 ||
                return_request_type == 2 ||
                return_request_type == 3 ||
                return_request_type == 4 ||
                return_request_type == 5) {
                valid_input = true;
            }else {
                std::cerr << "Please enter a valid Request-Type!" << std::endl;
            }
        } catch (const std::invalid_argument& e) {
            std::cerr << "Illegal Argument: Please enter a valid number!" << std::endl;
        } catch (const std::out_of_range& e) {
            std::cerr << "Out of Range: The input is too big or too low for a int!" << std::endl;
        }
    }

    return return_request_type;
}


uint16_t ExplainerShell::get_uid() {
    std::cout << "###### Please provide a user ID (or press 'e' to exit). ######" << std::endl;

    uint16_t return_uid = 0;
    bool valid_input = false;
    std::string user_input;

    while(!valid_input) {
        std::cout << "User ID: ";
        std::getline(std::cin, user_input);

        if(user_input == "e") {
            ros::shutdown();
            exit(0);
        }

        check_for_shutdown();

        try {
            const uint16_t permission_type_int = std::stoi(user_input);
            return_uid = static_cast<uint16_t>(permission_type_int);
            if(9 <= return_uid || return_uid <= 24) {
                valid_input = true;
            } else {
                std::cerr << "Please enter a valid user ID" << std::endl;
            }
        } catch (const std::invalid_argument& e) {
            std::cerr << "Illegal Argument: Please enter a valid NUMBER (uint16_t)!" << std::endl;
        } catch (const std::out_of_range& e) {
            std::cerr << "Out of Range: The input is too big or too low for a uint16_t!" << std::endl;
        }
    }

    return return_uid;
}

void ExplainerShell::run() {
    ros::Rate loop_rate(3);

    while (ros::ok()) {
        const uint16_t uid = get_uid();
        const int request_type = get_request_type();
        send_request(request_type, uid);
        loop_rate.sleep();
    }
}

bool ExplainerShell::send_request(const int request_type, const uint16_t uid) {
    hospital_msgs::GetParsedExplanation get_parsed_explanation;
    get_parsed_explanation.request.request_type = request_type;
    get_parsed_explanation.request.uid = uid;
    ROS_INFO("[EXPLAINER_SHELL] Sending Request (User -> Explainer-Server) ...");

    if(parsed_explanation_client.call(get_parsed_explanation)) {
        ROS_INFO("[EXPLAINER_SHELL] Response received (Explainer-Server -> User): ");

        std::cout << "---------------- Display Message ----------------" << std::endl;
        std::cout << get_parsed_explanation.response.parsed_explanation << std::endl;
        std::cout << "-------------------------------------------------" << std::endl;
        return true;
    }

    ROS_ERROR("[EXPLAINER_SHELL] Something went wrong! The Request (User -> Explainer-Server) was not successfull!");
    return false;
}




