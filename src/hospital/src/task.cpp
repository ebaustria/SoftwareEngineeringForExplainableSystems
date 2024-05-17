#include "task.h"
#include "ros/ros.h"

NodeStatus Task::tick_tree() {
    ROS_INFO("TICKING TREE");
    return tree.tickOnce();
}

Blackboard::Ptr Task::get_blackboard() {
    return tree.rootBlackboard();
}
