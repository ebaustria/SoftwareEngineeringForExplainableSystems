#ifndef ABSTRACT_TASK_H
#define ABSTRACT_TASK_H

#include "core/knowledge_base.h"
#include "scheduler/priority.h"
#include "behaviortree_cpp/bt_factory.h"
#include "ros/ros.h"

using namespace BT;

class PriorityScheduler;

class AbstractTask {
public:
    AbstractTask(PersonSharedPtr assigner, const char* name, BehaviorTreeFactory* factory);

    virtual ~AbstractTask();

    [[nodiscard]] Priority priority() const { return _priority; }

    virtual NodeStatus tick_tree();

    std::string name();
    void name(std::string name);

    std::string description();
    void description(std::string description);

    void init_queue_time();
    ros::Time queue_time() const;

    PersonSharedPtr assigner();

    Blackboard::Ptr blackboard();
private:
    BehaviorTreeFactory* _factory;
    std::string _description;
    ros::Time _queue_time;
    PersonSharedPtr _assigner;

protected:
    Tree _tree;
    Priority _priority;
    std::string _name;
};


#endif //ABSTRACT_TASK_H
