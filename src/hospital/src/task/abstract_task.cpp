#include "ros/ros.h"
#include "task/abstract_task.h"

AbstractTask::AbstractTask(const char* name, Priority initial_priority, BehaviorTreeFactory& factory, PriorityScheduler* priority_scheduler) {
    _name = name;
    _priority = initial_priority;
    _tree = factory.createTree(name);
    this->priority_scheduler = priority_scheduler;
}

AbstractTask::~AbstractTask() = default;

std::string AbstractTask::name() {
    return _name;
}

void AbstractTask::name(std::string name) {
    _name = std::move(name);
}

/*
NodeStatus AbstractTask::tick_tree() {
    ROS_INFO("TICKING TREE");
    return _tree.tickOnce();
}
*/

Blackboard::Ptr AbstractTask::blackboard() {
    return _tree.rootBlackboard();
}