#include "task/introduction_task.h"

IntroductionTask::IntroductionTask(const char* name, BehaviorTreeFactory* factory, PriorityScheduler* priority_scheduler) : AbstractTask(name, Priority::LOW, factory, priority_scheduler) {

}

NodeStatus IntroductionTask::tick_tree() {
    return AbstractTask::tick_tree();
}
