#include "ros/ros.h"
#include "scheduler/priority_scheduler.h"
#include "task/idle_tiago_task.h"

int main(int argc, char *argv[]) {
    ros::init(argc, argv, "hospital_main"); // create the node with the given arguments and a name

    PriorityScheduler priorityScheduler = PriorityScheduler();
    IdleTiagoTask idleTask = IdleTiagoTask("IDLE_TASK");
    priorityScheduler.enqueue(&idleTask);

    /*
     * Add additional startup tasks here
     */

    priorityScheduler.schedule(); // start the scheduling

    /* Here be dragons */
    return 0;
}

