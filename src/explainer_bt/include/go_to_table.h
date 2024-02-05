#ifndef EXPLAINER_BT_GO_TO_TABLE_H
#define EXPLAINER_BT_GO_TO_TABLE_H

#include <ros_action_node.h>
#include <delivery_bot_explainer_msgs/GoToTableAction.h>

using namespace BT;

struct Pose2D {
    double x, y, z;
};

struct Orientation {
    double x, y, z, w;
};

class GoToTable: public RosActionNode<delivery_bot_explainer_msgs::GoToTableAction> {
public:
    GoToTable(ros::NodeHandle& handle, const std::string& name, const NodeConfiguration & conf):
            RosActionNode<delivery_bot_explainer_msgs::GoToTableAction>(handle, name, conf) {}

    static PortsList providedPorts() {
        return {
                InputPort<Pose2D>("goal"),
                OutputPort<Orientation>("orientation") };
    }

    bool sendGoal(GoalType& goal) override {
        /*
        if (!getInput<Pose2D>("goal", goal.goal)) {
            // abort the entire action. Result in a FAILURE
            return false;
        }
        expected_result_ = 0 + 1 + 1 + 2 + 3 + 5 + 8; // supposing order is 5
        ROS_INFO("GoToTableAction: sending request");
         */
        return true;
    }

    NodeStatus onResult(const ResultType& res) override {
        /*
        ROS_INFO("GoToTableAction: result received");
        int fibonacci_result = 0;
        for( int n: res.sequence)
        {
            fibonacci_result += n;
        }
        if( fibonacci_result == expected_result_)
        {
            setOutput<int>("result", fibonacci_result);
            return NodeStatus::SUCCESS;
        }
        else{
            ROS_ERROR("FibonacciAction replied something unexpected: %d", fibonacci_result);
            return NodeStatus::FAILURE;
        }
         */
        return NodeStatus::SUCCESS;
    }

    virtual NodeStatus onFailedRequest(FailureCause failure) override {
        // ROS_ERROR("GoToTableAction request failed %d", static_cast<int>(failure));
        return NodeStatus::FAILURE;
    }

    void halt() override {
        if (status() == NodeStatus::RUNNING) {
            ROS_WARN("GoToTableAction halted");
            BaseClass::halt();
        }
    }

private:
    int expected_result_;
};

#endif //EXPLAINER_BT_GO_TO_TABLE_H
