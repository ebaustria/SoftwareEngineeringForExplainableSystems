#include "shell/explainer_shell.h"

#include <explainer_srvs/explainer_hospital_service.h>
#include <explainer_srvs/user_explainer_service.h>
#include <parser/json.hpp>

ExplainerShell::ExplainerShell() {
    user_client = node_handle_client.serviceClient<explainer_srvs::user_explainer_service>("user_explainer_service");
}


int8_t ExplainerShell::get_request_type() {
    std::cout << "###### Choose Request Type ######" << std::endl;
    std::cout << "(0) Check current Task" << std::endl;
    std::cout << "(1) Check last finished Task" << std::endl;
    std::cout << "(2) Check next Task" << std::endl;
    std::cout << "(e) exit" << std::endl;

    int8_t return_request_type = 0;
    bool validInput = false;
    std::string request_type;

    while(!validInput) {
        std::cout << "Request Type: ";
        std::getline(std::cin, request_type);

        if(request_type == "e") {
            ros::shutdown();
            exit(0);
        }

        try {
            const int request_type_int = std::stoi(request_type);
            return_request_type = static_cast<int8_t>(request_type_int);
            if(return_request_type == 0 || return_request_type == 1 || return_request_type == 2) {
                validInput = true;
            }else {
                std::cerr << "Please enter a valid Request-Type: 0 (Current Task), 1 (Last Task), 2 (Next Task)" << std::endl;
            }
        } catch (const std::invalid_argument& e) {
            std::cerr << "Illegal Argument: Please enter a valid number!" << std::endl;
        } catch (const std::out_of_range& e) {
            std::cerr << "Out of Range: The input is too big or too low for a int8_t!" << std::endl;
        }
    }

    return return_request_type;
}


int8_t ExplainerShell::get_permission_type() {
    std::cout << "###### Choose Permission Type ######" << std::endl;
    std::cout << "(0) Doctor" << std::endl;
    std::cout << "(1) Nurse" << std::endl;
    std::cout << "(2) Visitor, Default" << std::endl;
    std::cout << "(e) exit" << std::endl;

    int8_t return_permission_type = 0;
    bool validInput = false;
    std::string permission_type;

    while(!validInput) {
        std::cout << "Permission Type: ";
        std::getline(std::cin, permission_type);

        if(permission_type == "e") {
            ros::shutdown();
            exit(0);
        }

        try {
            const int permission_type_int = std::stoi(permission_type);
            return_permission_type = static_cast<int8_t>(permission_type_int);
            if(return_permission_type == 0 || return_permission_type == 1 || return_permission_type == 2) {
                validInput = true;
            } else {
                std::cerr << "Please enter a valid Permission-Type: 0 (Doctor), 1 (Nurse), 2 (Visitor / Default)" << std::endl;
            }
        } catch (const std::invalid_argument& e) {
            std::cerr << "Illegal Argument: Please enter a valid NUMBER (int8_t)!" << std::endl;
        } catch (const std::out_of_range& e) {
            std::cerr << "Out of Range: The input is too big or too low for an int8_t!" << std::endl;
        }
    }

    return return_permission_type;
}

void ExplainerShell::run() {
    ros::Rate loop_rate(3);

    while (ros::ok()) {
        const int8_t permission_type = get_permission_type();
        const int8_t request_type = get_request_type();
        send_request(request_type, permission_type);
        loop_rate.sleep();
    }
}

bool ExplainerShell::send_request(const int8_t request_type, const int8_t permission_type) {
    explainer_srvs::user_explainer_service user_explainer_request;
    user_explainer_request.request.data.request_type = request_type;
    user_explainer_request.request.data.permission_type = permission_type;
    ROS_INFO("Sending Request (User -> Explainer-Server) ...");

    if(user_client.call(user_explainer_request)) {
        ROS_INFO("Respons received (Explainer-Server -> User): ");

        nlohmann::json user_explainer_response = nlohmann::json::parse(user_explainer_request.response.data.response_data);

        std::cout << user_explainer_request.response.data.response_data << std::endl;
        std::cout << " " << std::endl;
        std::cout << "---------------- Display Message ----------------" << std::endl;

        if(request_type == 0) {
            std::cout << "I am currently working on the following task: " << user_explainer_response["name"] << std::endl;
        } else if(request_type == 1) {
            std::cout << "The last task I finished was the following: " << user_explainer_response["name"] << std::endl;
        } else if(request_type == 2) {
            std::cout << "The next task I will work on is the following: " << user_explainer_response["name"] << std::endl;
        }

        std::cout << "-------------------------------------------------";
        std::cout << " " << std::endl;
        return true;
    }

    ROS_ERROR("Something went wrong! The Request (User -> Explainer-Server) was not successfull!");
    return false;
}




