#include <random>
#include "task/idle_task.h"
#include "task/introduction_task.h"
#include <scheduler/priority_scheduler.h>


IdleTask::IdleTask(const char* name, BehaviorTreeFactory* behavior_tree_factory, PriorityScheduler* priority_scheduler) : AbstractTask(name, Priority::IDLE, behavior_tree_factory, priority_scheduler) {
    description("This task is the IDLE Task. It should be the only one in the task queue. \n"
                "If there is only the idle task left in the task queue, the idle task will be executed, "
                "creating a specific amount of new random tasks. \n"
                "Finally this task is reenqueued into the queue.");

    // Initialize Random Task Array
    for(int i = 0; i < _RANDOM_ARRAY_BUFFER_SIZE; i++) {
        // create IntroduceTask dynamically to prevent localization of Tasks created in the for loop
        char name_buf[50];
        if(i < 3) {
            strcpy(name_buf, "IntroductionTask");
            task_gate[i] = new IntroductionTask(name_buf, behavior_tree_factory, priority_scheduler);
        } else if(i < 7) {
            strcpy(name_buf, "TaskA");
            task_gate[i] = new IntroductionTask(name_buf, behavior_tree_factory, priority_scheduler);
        } else {
            strcpy(name_buf, "TaskB");
            task_gate[i] = new IntroductionTask(name_buf, behavior_tree_factory, priority_scheduler);
        }
    }

    // add ros timer
    // ros::Timer timer = ros::NodeHandle::createTimer(ros::Duration(10), _create_random_tasks(ros::TimerEvent::current_expected));

}

void IdleTask::_create_random_tasks(const ros::TimerEvent& event) {
    ROS_INFO("Creating random tasks...");
}


IdleTask::~IdleTask() {
    for(int i = 0; i < _RANDOM_ARRAY_BUFFER_SIZE; i++) {
        delete task_gate[i];
    }
}
