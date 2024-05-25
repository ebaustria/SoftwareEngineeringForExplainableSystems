#include "ros/ros.h"
#include "scheduler/priority_scheduler.h"
#include "task/idle_tiago_task.h"

int main(int argc, char *argv[]) {
    ros::init(argc, argv, "hospital_main"); // create the node with the given arguments and a name

    PriorityScheduler priority_scheduler;
    IdleTiagoTask idle_tiago_task(&priority_scheduler, "IDLE_TASK");

    priority_scheduler.enqueue(&idle_tiago_task);

    /*
     * Add additional startup tasks here
     */

    priority_scheduler.run(); // start the scheduling

    /* Here be dragons */
    return 0;
}

