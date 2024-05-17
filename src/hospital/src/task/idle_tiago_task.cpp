#include <random>
#include "task/idle_tiago_task.h"
#include "ros/ros.h"

#include <iostream>

IdleTiagoTask::IdleTiagoTask(const std::string name) : TiagoTask(Priority::IDLE, name) {
    description("This task is the IDLE Task. It should be the only one in the task queue. \n"
                "If there is only the idle task left in the task queue, the idle task will be executed, "
                "creating a specific amount of new random tasks. \n"
                "Finally this task is reenqueued into the queue.");
}

void IdleTiagoTask::execute(){

    TiagoTask::execute();
    ros::Time::init();

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    ros::Rate sleep_rate(0.1); // 1 hz

    double rand;
    while (true) {
        rand = dis(gen);
        std::cout << "Creating new task: " << rand << std::endl;
        sleep_rate.sleep();
    }
}


