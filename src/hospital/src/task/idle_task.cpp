#include <random>
#include "task/idle_tiago_task.h"
#include "task/introduce_task.h"
#include <scheduler/priority_scheduler.h>
#include "ros/ros.h"

#include <iostream>


IdleTiagoTask::IdleTiagoTask(PriorityScheduler* priority_scheduler, const std::string name) : TiagoTask(Priority::IDLE, priority_scheduler, name) {
    description("This task is the IDLE Task. It should be the only one in the task queue. \n"
                "If there is only the idle task left in the task queue, the idle task will be executed, "
                "creating a specific amount of new random tasks. \n"
                "Finally this task is reenqueued into the queue.");

    // Ros
    ros::Time::init();

    // Initialize Random Task Array
    for(int i = 0; i < _RANDOM_ARRAY_BUFFER_SIZE; i++) {
        // create IntroduceTask dynamically to prevent localization of Tasks created in the for loop
        task_gate[i] = new IntroduceTask(priority_scheduler, "INTRODUCE_" + std::to_string(i));
    }

    std::cout << sizeof task_gate / 64 << std::endl;

}

IdleTiagoTask::~IdleTiagoTask() {
    for(int i = 0; i < _RANDOM_ARRAY_BUFFER_SIZE; i++) {
        delete task_gate[i];
    }
}


void IdleTiagoTask::execute(){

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

    std::cout << "Tasks created: " << task_counter << std::endl;

    // Enqueue into priority queue
    this->priority_scheduler->enqueue(this);
}


