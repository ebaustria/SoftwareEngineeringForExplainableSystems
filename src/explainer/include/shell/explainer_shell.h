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

    uint8_t get_request_type();

    uint8_t get_uid();

    bool send_request(uint8_t request_type, uint8_t uid);

};

#endif //EXPLAINER_SHELL_H
