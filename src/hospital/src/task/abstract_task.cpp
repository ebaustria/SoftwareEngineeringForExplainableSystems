#include "task/abstract_task.h"

#include <rosconsole/macros_generated.h>
#include <scheduler/priority_scheduler.h>

AbstractTask::AbstractTask(const char* name, Priority initial_priority, BehaviorTreeFactory* factory, PriorityScheduler* priority_scheduler) {
    _name = name;
    _priority = initial_priority;
    _tree = factory->createTree(name);

    this->_factory = factory;
    this->priority_scheduler = priority_scheduler;
}

AbstractTask::AbstractTask(const char* name, BehaviorTreeFactory* factory) : _name(name), _factory(factory) {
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
    _description = std::move(_description);
}

Blackboard::Ptr AbstractTask::blackboard() {
    return _tree.rootBlackboard();
}

NodeStatus AbstractTask::tick_tree() {
    ROS_INFO("Executing Task: %s", name().c_str());
    return _tree.tickOnce();
}
