#ifndef ROBOT_STATE_H
#define ROBOT_STATE_H

#include <string>
#include <behaviortree_cpp/bt_factory.h>
#include "scheduler/priority_scheduler.h"
#include <knowledge_base/kb_types.h>
#include <task/abstract_task.h>
#include <memory>

struct Subtask {
    uint16_t uid;
    std::string name;
    std::string path;
    NodeType type;
};

struct FailedTask {
    std::string task_name;
    std::string failure_reason;
    Priority priority;
    PersonSharedPtr assigner;
};

class RobotState {
public:
    void init_scenario_a(PoseSharedPtr pose);
    void init_scenario_b(PoseSharedPtr pose);
    TaskSharedPtr current_task();
    void set_current_task(TaskSharedPtr current_task);
    void snacks(int s);
    void meds(int m);
    void cleaning_supplies(int cs);
    void current_subtask(Subtask& subtask);
    void set_last_failure(FailureReason reason);
    int snacks();
    int meds();
    int cleaning_supplies();
    PoseSharedPtr current_pose();
    Subtask current_subtask();
    FailedTask last_failure();

private:
    inline static std::string empty_string;
    inline static PersonSharedPtr empty_ptr = nullptr;
    inline static Priority idle = Priority::IDLE;
    inline static FailureExplanations _failure_explanations;

    int _snacks, _meds, _cleaning_supplies;
    FailedTask _last_failure{ empty_string, empty_string, Priority::IDLE, nullptr };
    PoseSharedPtr _current_pose;
    Subtask _current_subtask;
    TaskSharedPtr _current_task;
    void init_base(PoseSharedPtr pose);
};

#endif//ROBOT_STATE_H