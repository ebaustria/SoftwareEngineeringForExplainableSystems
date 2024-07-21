#include "task/abstract_task.h"

#include <rosconsole/macros_generated.h>
#include <scheduler/priority_scheduler.h>

AbstractTask::AbstractTask(PersonSharedPtr assigner, const char* name, BehaviorTreeFactory* factory) : _assigner(assigner), _name(name), _factory(factory) {
    _tree = _factory->createTree(name);
}

AbstractTask::~AbstractTask() = default;

std::string AbstractTask::name() {
    return _name;
}

void AbstractTask::name(std::string name) {
    _name = std::move(name);
}

std::string AbstractTask::description() {
    return _description;
}

void AbstractTask::description(std::string description) {
    _description = std::move(description);
}

void AbstractTask::init_queue_time() {
    _queue_time = ros::Time::now();
}

ros::Time AbstractTask::queue_time() const {
    return _queue_time;
}

PersonSharedPtr AbstractTask::assigner() {
    return _assigner;
}

Blackboard::Ptr AbstractTask::blackboard() {
    return _tree.rootBlackboard();
}

NodeStatus AbstractTask::tick_tree() {
    // ROS_INFO("Executing Task: %s", name().c_str());
    return _tree.tickOnce();
}
