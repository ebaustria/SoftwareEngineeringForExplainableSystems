#ifndef EXPLAINER_SHELL_H
#define EXPLAINER_SHELL_H
#include <ros/node_handle.h>

class ExplainerShell {
private:
    ros::NodeHandle nh;
    ros::ServiceClient parsed_explanation_client;

public:
    ExplainerShell();

    void run();

    int get_request_type();

    uint16_t get_uid();

    bool send_request(int request_type, uint16_t uid);

};

#endif //EXPLAINER_SHELL_H
