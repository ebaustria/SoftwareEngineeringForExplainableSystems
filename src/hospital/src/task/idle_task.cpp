#include <random>
#include "task/idle_task.h"
#include "task/introduce_task.h"
#include <scheduler/priority_scheduler.h>
#include "ros/ros.h"

#include <iostream>


IdleTask::IdleTask(PriorityScheduler* priority_scheduler, const char* name, BehaviorTreeFactory& behavior_tree_factory) : Task(name, Priority::IDLE, behavior_tree_factory, priority_scheduler, name) {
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
        if(i < 5) {
            strcpy(name_buf, "TaskA");
        }else {
            strcpy(name_buf, "TaskB");
        }
        task_gate[i] = new IntroduceTask(priority_scheduler, name_buf, behavior_tree_factory);
    }

    std::cout << sizeof task_gate / 64 << std::endl;

}

IdleTask::~IdleTask() {
    for(int i = 0; i < _RANDOM_ARRAY_BUFFER_SIZE; i++) {
        delete task_gate[i];
    }
}


NodeStatus IdleTask::tick_tree(){
    /*
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 9);

    ros::Rate sleep_rate(0.5); // 0.5 Hz --> every 5 seconds
    for(int i = 0; i < 3; i++) {
        const int rand = dis(gen);
        priority_scheduler->enqueue(task_gate[rand]);
        std::cout << "Enqueued new task: " << (task_gate[rand])->name() << std::endl;
        task_counter++;
    }

    sleep_rate.sleep();

    std::cout << "Tasks created in total: " << task_counter << std::endl;
    */

    // Enqueue into priority queue
    this->priority_scheduler->enqueue(this);

    return _tree.tickOnce();
}


