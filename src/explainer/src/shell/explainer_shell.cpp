#include "shell/explainer_shell.h"

#include <explainer_srvs/explainer_hospital_service.h>
#include <explainer_srvs/user_explainer_service.h>

ExplainerShell::ExplainerShell() {
    user_client = node_handle_client.serviceClient<explainer_srvs::user_explainer_service>("user_explainer_service");
}


int8_t ExplainerShell::get_request_type() {
    std::cout << "###### Choose Request Type ######" << std::endl;
    std::cout << "(0) Check current Task" << std::endl;
    std::cout << "(1) Check last finished Task" << std::endl;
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
            validInput = true;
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
            validInput = true;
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
        const int8_t request_type = get_request_type();
        const int8_t permission_type = get_permission_type();
        send_request(request_type, permission_type);
        loop_rate.sleep();
    }
}

bool ExplainerShell::send_request(const int8_t request_type, const int8_t permission_type) {
    explainer_srvs::user_explainer_service user_explainer_request;
    user_explainer_request.request.data.request_type = request_type;
    user_explainer_request.request.data.permission_type = permission_type;
    if(user_client.call(user_explainer_request)) {
        ROS_INFO("Request sent (User -> Explainer-Server)");
        ROS_INFO("Reponse: \n");
        std::cout << user_explainer_request.response.data.response_data << std::endl;
        std::cout << " " << std::endl;
        return true;
    }

    ROS_ERROR("Something went wrong! The Request (User -> Explainer-Server) was not successfull!");
    return false;
}




