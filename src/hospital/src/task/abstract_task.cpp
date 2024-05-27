#include "ros/ros.h"
#include "task/abstract_task.h"

AbstractTask::AbstractTask(const char* name, Priority initial_priority, BehaviorTreeFactory& factory, PriorityScheduler* priority_scheduler) {
    _name = name;
    _priority = initial_priority;

    // TODO: Causing problems when running tests as there are no trees
    // We probably should create a separate method for the behaviour-tree attribute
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