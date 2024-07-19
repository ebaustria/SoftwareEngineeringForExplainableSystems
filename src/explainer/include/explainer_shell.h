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

    int get_uid();

    bool send_request(int request_type, int uid);

};

#endif //EXPLAINER_SHELL_H
