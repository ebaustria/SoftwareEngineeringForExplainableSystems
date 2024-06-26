#include <gtest/gtest.h>
#include <ros/ros.h>

#include "scheduler/priority.h"
#include "scheduler/priority_scheduler.h"

#include <task/introduction_task.h>
#include <task/simple_task.h>

#include "core/tree_loader.h"

#include "tree_nodes/introduction_action_node.h"

#include <tree_nodes/idle_action_node.h>
#include <tree_nodes/simple_task_action_node.h>

#include "task/abstract_task.h"

BehaviorTreeFactory factory;

class PrioritySchedulerTestSuite : public ::testing::Test {
protected:
    static void SetUpTestCase() {
        std::cout << "Preparing Tests" << std::endl;
        factory.registerNodeType<IdleActionNode>("IdleActionNode");
        factory.registerNodeType<SimpleTaskActionNode>("SimpleTaskActionNode");
        factory.registerNodeType<IntroductionActionNode>("IntroductionActionNode");
        TreeLoader::register_trees(factory);
    }

    static void TearDownTestCase() {
        std::cout << "Finishing Test Environment" << std::endl;
    }
};

TEST_F(PrioritySchedulerTestSuite, EnqueueTaskTest) {
    PriorityScheduler scheduler;

    SimpleTask mock_task("SimpleTask", Priority::MEDIUM, &factory, &scheduler);
    scheduler.enqueue(&mock_task);

    ASSERT_EQ(1, scheduler.size());
}


TEST_F(PrioritySchedulerTestSuite, DequeueTaskTest) {
    PriorityScheduler scheduler;

    SimpleTask mock_task("SimpleTask", Priority::MEDIUM, &factory, &scheduler);
    scheduler.enqueue(&mock_task);
    AbstractTask* next_task = scheduler.dequeue();

    ASSERT_EQ(0, scheduler.size());
    ASSERT_NE(nullptr, next_task);
}

TEST_F(PrioritySchedulerTestSuite, CorrectSortedAndOrderedTest) {
    PriorityScheduler scheduler;
    SimpleTask mock_task_idle("SimpleTask", Priority::IDLE, &factory, &scheduler);
    SimpleTask mock_task_low("SimpleTask", Priority::LOW, &factory, &scheduler);
    SimpleTask mock_task_medium("SimpleTask", Priority::MEDIUM, &factory, &scheduler);
    SimpleTask mock_task_high("SimpleTask", Priority::HIGH, &factory, &scheduler);
    SimpleTask mock_task_emergency("SimpleTask", Priority::EMERGENCY, &factory, &scheduler);

    scheduler.enqueue(&mock_task_idle);
    scheduler.enqueue(&mock_task_low);
    scheduler.enqueue(&mock_task_medium);
    scheduler.enqueue(&mock_task_high);
    scheduler.enqueue(&mock_task_emergency);

    ASSERT_EQ(Priority::EMERGENCY, scheduler.top()->priority());
    scheduler.dequeue();

    ASSERT_EQ(Priority::HIGH, scheduler.top()->priority());
    scheduler.dequeue();

    ASSERT_EQ(Priority::MEDIUM, scheduler.top()->priority());
    scheduler.dequeue();

    ASSERT_EQ(Priority::LOW, scheduler.top()->priority());
    scheduler.dequeue();

    ASSERT_EQ(Priority::IDLE, scheduler.top()->priority());
    scheduler.dequeue();
}

TEST_F(PrioritySchedulerTestSuite, CorrectAccessedIndexTest) {
    PriorityScheduler scheduler;

    SimpleTask mock_task_low("SimpleTask", Priority::LOW, &factory, &scheduler);
    SimpleTask mock_task_medium("SimpleTask", Priority::MEDIUM, &factory, &scheduler);

    scheduler.enqueue(&mock_task_low);
    scheduler.enqueue(&mock_task_medium);

    ASSERT_EQ(Priority::LOW, scheduler.index(1)->priority());
}

TEST_F(PrioritySchedulerTestSuite, TaskCompletedEnqueuedIntoHistoryQueue) {
    PriorityScheduler scheduler;

    SimpleTask mock_task("SimpleTask", Priority::LOW, &factory, &scheduler);

    scheduler.enqueue(&mock_task);

    AbstractTask* current_task = scheduler.dequeue();
    // TODO: Test that it gets automatically enqueued into the history queue

    scheduler.enqueue_history_task(new HistoryTask(current_task->name(), current_task->priority(), NodeStatus::SUCCESS));

    ASSERT_EQ(1, scheduler.history().size());
}