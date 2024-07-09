#include "task/introduction_task.h"

IntroductionTask::IntroductionTask(const char* name, BehaviorTreeFactory* factory) : AbstractTask(name, factory) {

}

NodeStatus IntroductionTask::tick_tree() {
    return AbstractTask::tick_tree();
}
