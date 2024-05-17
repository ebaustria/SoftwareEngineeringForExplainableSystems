#include <gtest/gtest.h>
#include <ros/ros.h>

#include "scheduler/priority.h"
#include "scheduler/priority_scheduler.h"

#include <task/tiago_task.h>

#include "task/abstract_tiago_task.h"


TEST(PrioritySchedulerTestSuite, EnqueueTaskTest) {
    PriorityScheduler scheduler = PriorityScheduler();

    TiagoTask mock_task = TiagoTask(Priority::MEDIUM, "Medium-Task");
    scheduler.enqueue(&mock_task);

    ASSERT_EQ(1, scheduler.priority_queue().size());
}

TEST(PrioritySchedulerTestSuite, DequeueTaskTest) {
    PriorityScheduler scheduler = PriorityScheduler();

    TiagoTask mock_task = TiagoTask(Priority::MEDIUM, "Medium-Task");
    scheduler.enqueue(&mock_task);
    AbstractTiagoTask* next_task = scheduler.dequeue();

    ASSERT_EQ(0, scheduler.priority_queue().size());
    ASSERT_NE(nullptr, next_task);
}

TEST(PrioritySchedulerTestSuite, CorrectSortedAndOrderedTest) {
    PriorityScheduler scheduler = PriorityScheduler();
    TiagoTask mock_test_idle = TiagoTask(Priority::IDLE, "Idle-Task");
    TiagoTask mock_test_low = TiagoTask(Priority::LOW, "Low-Task");
    TiagoTask mock_test_medium = TiagoTask(Priority::MEDIUM, "Medium-Task");
    TiagoTask mock_test_high = TiagoTask(Priority::HIGH, "High-Task");
    TiagoTask mock_test_emergency = TiagoTask(Priority::EMERGENCY, "Emergency-Task");

    scheduler.enqueue(&mock_test_idle);
    scheduler.enqueue(&mock_test_low);
    scheduler.enqueue(&mock_test_medium);
    scheduler.enqueue(&mock_test_high);
    scheduler.enqueue(&mock_test_emergency);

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

}
