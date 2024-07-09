#include <random>
#include "task/idle_task.h"
#include "task/introduction_task.h"
#include <scheduler/priority_scheduler.h>


IdleTask::IdleTask(const char* name, BehaviorTreeFactory* factory) : AbstractTask(name, factory) {
    description("This task is the IDLE Task. It should be the only one in the task queue. \n"
                "If there is only the idle task left in the task queue, the idle task will be executed, "
                "creating a specific amount of new random tasks. \n"
                "Finally this task is reenqueued into the queue.");
    // add ros timer
    // ros::Timer timer = ros::NodeHandle::createTimer(ros::Duration(10), _create_random_tasks(ros::TimerEvent::current_expected));

}

void IdleTask::_create_random_tasks(const ros::TimerEvent& event) {
    ROS_INFO("Creating random tasks...");
}
