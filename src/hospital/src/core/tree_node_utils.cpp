#include "core/tree_node_utils.h"


void short_sleep() {
    ros::Duration(5.0).sleep();
}

void long_sleep() {
    ros::Duration(7.0).sleep();
}
