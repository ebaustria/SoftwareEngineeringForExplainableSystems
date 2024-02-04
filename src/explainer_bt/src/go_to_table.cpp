#include <go_to_table.h>

BT::NodeStatus GoToTable::onStart() {
    if (!getInput<Pose2D>("goal", goal)) {
        throw BT::RuntimeError("missing required input [goal]");
    }
    printf("[ GoToTable: SEND REQUEST ]. goal: x=%f y=%f theta=%f\n",
           goal.x, goal.y, goal.theta);

    completion_time = chr::system_clock::now() + chr::milliseconds(10000);

    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus GoToTable::onRunning() {
    // Pretend that we are checking if the reply has been received
    // you don't want to block inside this function too much time.
    // std::this_thread::sleep_for(chr::milliseconds(10));

    // Pretend that, after a certain amount of time,
    // we have completed the operation
    if(chr::system_clock::now() >= completion_time) {
        std::cout << "[ GoToTable: FINISHED ]" << std::endl;
        return BT::NodeStatus::SUCCESS;
    }
    return BT::NodeStatus::RUNNING;
}

void GoToTable::onHalted() {
    printf("[ GoToTable: ABORTED ]");
}
/*
BT::NodeStatus GoToTable::tick() {
    std::cout << "GoToTable: " << this->name() << std::endl;
    return BT::NodeStatus::SUCCESS;
}
*/