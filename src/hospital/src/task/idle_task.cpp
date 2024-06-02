#include <random>
#include "task/idle_task.h"
#include "task/introduction_task.h"
#include <scheduler/priority_scheduler.h>


IdleTask::IdleTask(const char* name, BehaviorTreeFactory& behavior_tree_factory, PriorityScheduler* priority_scheduler) : Task(name, Priority::IDLE, behavior_tree_factory, priority_scheduler, name) {
    description("This task is the IDLE Task. It should be the only one in the task queue. \n"
                "If there is only the idle task left in the task queue, the idle task will be executed, "
                "creating a specific amount of new random tasks. \n"
                "Finally this task is reenqueued into the queue.");

    // Ros
    ros::Time::init();

    // Initialize Random Task Array
    for(int i = 0; i < _RANDOM_ARRAY_BUFFER_SIZE; i++) {
        // create IntroduceTask dynamically to prevent localization of Tasks created in the for loop
        char name_buf[50];
        if(i < 3) {
            strcpy(name_buf, "IntroductionTask");
            task_gate[i] = new IntroductionTask(name_buf, behavior_tree_factory, priority_scheduler);
        } else if(i < 7) {
            strcpy(name_buf, "TaskA");
            task_gate[i] = new Task(name_buf, Priority::HIGH, behavior_tree_factory, priority_scheduler);
        } else {
            strcpy(name_buf, "TaskB");
            task_gate[i] = new Task(name_buf, Priority::MEDIUM, behavior_tree_factory, priority_scheduler);
        }
    }

}

IdleTask::~IdleTask() {
    for(int i = 0; i < _RANDOM_ARRAY_BUFFER_SIZE; i++) {
        delete task_gate[i];
    }
}

NodeStatus IdleTask::execute(){

    ROS_INFO("%s called: creating new tasks...", this->name().c_str());
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 9);

    for(int i = 0; i < 3; i++) {
        const int rand = dis(gen);
        priority_scheduler->enqueue(task_gate[rand]);
        ROS_INFO("New Task created: %s", task_gate[rand]->name().c_str());
        task_counter++;
    }

    ROS_INFO("Tasks created in total: %i", task_counter);

    // Enqueue into priority queue
    this->priority_scheduler->enqueue(this);

    return _tree.tickOnce();
}


