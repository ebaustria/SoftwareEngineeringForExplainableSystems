#include "task/introduce_task.h"
#include <iostream>

IntroduceTask::IntroduceTask(PriorityScheduler* priority_scheduler, std::string name) : TiagoTask(Priority::LOW, priority_scheduler, name) {

}

void IntroduceTask::execute() {
    std::cout << "Executing Task: " << this->name() << std::endl;
    TiagoTask::execute();
}

