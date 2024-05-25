#include <gtest/gtest.h>
#include <ros/ros.h>

#include "scheduler/priority.h"
#include "scheduler/priority_scheduler.h"

#include <task/tiago_task.h>

#include "task/abstract_tiago_task.h"


TEST(PrioritySchedulerTestSuite, EnqueueTaskTest) {
    PriorityScheduler scheduler;

    TiagoTask mock_task(Priority::MEDIUM, &scheduler, "Medium-Task");
    scheduler.enqueue(&mock_task);

    ASSERT_EQ(1, scheduler.priority_queue().size());
}

TEST(PrioritySchedulerTestSuite, DequeueTaskTest) {
    PriorityScheduler scheduler;

    TiagoTask mock_task(Priority::MEDIUM, &scheduler, "Medium-Task");
    scheduler.enqueue(&mock_task);
    AbstractTiagoTask* next_task = scheduler.dequeue();

    ASSERT_EQ(0, scheduler.priority_queue().size());
    ASSERT_NE(nullptr, next_task);
}

TEST(PrioritySchedulerTestSuite, CorrectSortedAndOrderedTest) {
    PriorityScheduler scheduler;
    TiagoTask mock_task_idle(Priority::IDLE, &scheduler, "Idle-Task");
    TiagoTask mock_task_low(Priority::LOW, &scheduler, "Low-Task");
    TiagoTask mock_task_medium(Priority::MEDIUM, &scheduler, "Medium-Task");
    TiagoTask mock_task_high(Priority::HIGH, &scheduler, "High-Task");
    TiagoTask mock_task_emergency(Priority::EMERGENCY, &scheduler, "Emergency-Task");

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

    TiagoTask mock_task_emergency_2(Priority::EMERGENCY, &scheduler, "Emergency-Task-2");

    scheduler.enqueue(&mock_task_emergency_2);

    scheduler.dequeue(); // Dequeue first emergency mock task

    // Check that second emergency mock task matches
    ASSERT_EQ("Emergency-Task-2", dynamic_cast<TiagoTask*>(scheduler.priority_queue().top())->name());
}
