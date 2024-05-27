#include <gtest/gtest.h>
#include <ros/ros.h>

#include "scheduler/priority.h"
#include "scheduler/priority_scheduler.h"

#include <task/task.h>

#include "task/abstract_task.h"

BehaviorTreeFactory factory;


TEST(PrioritySchedulerTestSuite, EnqueueTaskTest) {
    PriorityScheduler scheduler;

    Task mock_task("Medium-Task", Priority::MEDIUM, factory, &scheduler);
    scheduler.enqueue(&mock_task);

    ASSERT_EQ(1, scheduler.priority_queue().size());
}

TEST(PrioritySchedulerTestSuite, DequeueTaskTest) {
    PriorityScheduler scheduler;

    Task mock_task("Medium-Task", Priority::MEDIUM, factory, &scheduler);
    scheduler.enqueue(&mock_task);
    AbstractTask* next_task = scheduler.dequeue();

    ASSERT_EQ(0, scheduler.priority_queue().size());
    ASSERT_NE(nullptr, next_task);
}

TEST(PrioritySchedulerTestSuite, CorrectSortedAndOrderedTest) {
    PriorityScheduler scheduler;
    Task mock_task_idle("Idle-Task", Priority::IDLE, factory, &scheduler);
    Task mock_task_low("Low-Task", Priority::LOW, factory, &scheduler);
    Task mock_task_medium("Medium-Task", Priority::MEDIUM, factory, &scheduler);
    Task mock_task_high("High-Task", Priority::HIGH, factory, &scheduler);
    Task mock_task_emergency("Emergency-Task", Priority::EMERGENCY, factory, &scheduler);

    scheduler.enqueue(&mock_task_idle);
    scheduler.enqueue(&mock_task_low);
    scheduler.enqueue(&mock_task_medium);
    scheduler.enqueue(&mock_task_high);
    scheduler.enqueue(&mock_task_emergency);

    ASSERT_EQ(Priority::EMERGENCY, scheduler.priority_queue().top()->priority());
    scheduler.dequeue();

    ASSERT_EQ(Priority::HIGH, scheduler.priority_queue().top()->priority());
    scheduler.dequeue();

    ASSERT_EQ(Priority::MEDIUM, scheduler.priority_queue().top()->priority());
    scheduler.dequeue();

    ASSERT_EQ(Priority::LOW, scheduler.priority_queue().top()->priority());
    scheduler.dequeue();

    ASSERT_EQ(Priority::IDLE, scheduler.priority_queue().top()->priority());
    scheduler.dequeue();

    // TODO: Check that if more than one of a Task with the same priority are in
    // FIFO and are executed before the other tasks with a lower priority

    scheduler.enqueue(&mock_task_idle);
    scheduler.enqueue(&mock_task_low);
    scheduler.enqueue(&mock_task_medium);
    scheduler.enqueue(&mock_task_high);
    scheduler.enqueue(&mock_task_emergency);

    Task mock_task_emergency_2("Emergency-Task-2", Priority::IDLE, factory, &scheduler);

    scheduler.enqueue(&mock_task_emergency_2);

    scheduler.dequeue(); // Dequeue first emergency mock task

    // Check that second emergency mock task matches
    ASSERT_EQ("Emergency-Task-2", dynamic_cast<Task*>(scheduler.priority_queue().top())->name());
}
