#ifndef EXPLAINER_SHELL_H
#define EXPLAINER_SHELL_H
#include <ros/node_handle.h>

class ExplainerShell {
private:
    ros::NodeHandle node_handle_client;
    ros::ServiceClient user_client;

public:
    ExplainerShell();

    void run();

    int8_t get_request_type();

    int8_t get_permission_type();

    bool send_request(int8_t request_type, int8_t permission_type);

};

#endif //EXPLAINER_SHELL_H
