#include <gtest/gtest.h>
#include <ros/ros.h>

#include "scheduler/priority.h"
#include "scheduler/priority_scheduler.h"

#include "core/tree_loader.h"

#include "tree_nodes/some_simple_action_node.h"
#include "tree_nodes/introduction_action_node.h"

#include <task/task.h>
#include <tree_nodes/idle_action_node.h>

#include "task/abstract_task.h"

BehaviorTreeFactory factory;

class PrioritySchedulerTestSuite : public ::testing::Test {
protected:
    static void SetUpTestCase() {
        std::cout << "Preparing Tests" << std::endl;
        factory.registerNodeType<SomeSimpleActionNode>("SomeSimpleActionNode");
        factory.registerNodeType<IdleActionNode>("IdleActionNode");
        factory.registerNodeType<SomeSimpleActionNode>("IntroductionActionNode");
        TreeLoader::register_trees(factory);
    }

    static void TearDownTestCase() {
        std::cout << "Finishing Test Environment" << std::endl;
    }
};

TEST_F(PrioritySchedulerTestSuite, EnqueueTaskTest) {
    PriorityScheduler scheduler;

    Task mock_task("TaskA", Priority::MEDIUM, factory, &scheduler);
    scheduler.enqueue(&mock_task);

    ASSERT_EQ(1, scheduler.size());
}


TEST_F(PrioritySchedulerTestSuite, DequeueTaskTest) {
    PriorityScheduler scheduler;

    Task mock_task("TaskA", Priority::MEDIUM, factory, &scheduler);
    scheduler.enqueue(&mock_task);
    AbstractTask* next_task = scheduler.dequeue();

    ASSERT_EQ(0, scheduler.size());
    ASSERT_NE(nullptr, next_task);
}

TEST_F(PrioritySchedulerTestSuite, CorrectSortedAndOrderedTest) {
    PriorityScheduler scheduler;
    Task mock_task_idle("IdleTask", Priority::IDLE, factory, &scheduler);
    Task mock_task_low("TaskA", Priority::LOW, factory, &scheduler);
    Task mock_task_medium("TaskB", Priority::MEDIUM, factory, &scheduler);
    Task mock_task_high("IntroductionTask", Priority::HIGH, factory, &scheduler);
    Task mock_task_emergency("TaskA", Priority::EMERGENCY, factory, &scheduler);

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

    Task mock_task_low("TaskA", Priority::LOW, factory, &scheduler);
    Task mock_task_medium("TaskB", Priority::MEDIUM, factory, &scheduler);

    scheduler.enqueue(&mock_task_low);
    scheduler.enqueue(&mock_task_medium);

    ASSERT_EQ("TaskA", scheduler.index(1)->name());
}