#include "task/introduction_task.h"

IntroductionTask::IntroductionTask(PersonSharedPtr assigner, const char* name, BehaviorTreeFactory* factory) : AbstractTask(assigner, name, factory) {

}

NodeStatus IntroductionTask::tick_tree() {
    return AbstractTask::tick_tree();
}
