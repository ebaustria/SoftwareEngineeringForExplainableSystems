#ifndef EXPLAINER_BT_GO_TO_TABLE_H
#define EXPLAINER_BT_GO_TO_TABLE_H

#include <ros_action_node.h>
#include <string_view>
#include <delivery_bot_explainer_msgs/GoToTableAction.h>

using namespace BT;

struct Position3D {
    double x, y, z;
};

struct Orientation {
    double x, y, z, w;
};

inline bool check_dim_proximity(double pos_dim, double goal_dim) {
    return std::abs(pos_dim - goal_dim) < 0.15;
}

namespace BT {
    template <> inline Position3D convertFromString(StringView str) {
        // We expect real numbers separated by semicolons
        auto parts = splitString(str, ';');
        if (parts.size() != 3) {
            throw RuntimeError("invalid input)");
        }
        else {
            Position3D output;
            output.x     = convertFromString<double>(parts[0]);
            output.y     = convertFromString<double>(parts[1]);
            output.z     = convertFromString<double>(parts[2]);
            return output;
        }
    }

    template <> inline Orientation convertFromString(StringView str) {
        // We expect real numbers separated by semicolons
        auto parts = splitString(str, ';');
        if (parts.size() != 4) {
            throw RuntimeError("invalid input)");
        }
        else {
            Orientation output;
            output.x     = convertFromString<double>(parts[0]);
            output.y     = convertFromString<double>(parts[1]);
            output.z     = convertFromString<double>(parts[2]);
            output.w     = convertFromString<double>(parts[3]);
            return output;
        }
    }
}

class GoToTable: public RosActionNode<delivery_bot_explainer_msgs::GoToTableAction> {
public:
    GoToTable(ros::NodeHandle& handle, const std::string& name, const NodeConfiguration & conf):
            RosActionNode<delivery_bot_explainer_msgs::GoToTableAction>(handle, name, conf) {}

    bool check_goal_reached(const geometry_msgs::PoseStamped& current_pos) {
        bool x_reached = check_dim_proximity(current_pos.pose.position.x, expected_result.x);
        bool y_reached = check_dim_proximity(current_pos.pose.position.y, expected_result.y);
        bool z_reached = check_dim_proximity(current_pos.pose.position.z, expected_result.z);

        return x_reached && y_reached && z_reached;
    }

    static PortsList providedPorts() {
        return {
                InputPort<Position3D>("goal"),
                InputPort<Orientation>("orientation"),
                OutputPort<Position3D>("end_location")};
    }

    bool sendGoal(GoalType& goal) override {
        Position3D goal_container;
        Orientation orientation_container;

        if (!getInput<Position3D>("goal", goal_container)) {
            return false;
        }
        if (!getInput<Orientation>("orientation", orientation_container)) {
            return false;
        }

        goal.goal.header.stamp = ros::Time::now();
        goal.goal.header.frame_id = "map";
        goal.goal.pose.position.x = goal_container.x;
        goal.goal.pose.position.y = goal_container.y;
        goal.goal.pose.position.z = goal_container.z;

        goal.goal.pose.orientation.x = orientation_container.x;
        goal.goal.pose.orientation.y = orientation_container.y;
        goal.goal.pose.orientation.z = orientation_container.z;
        goal.goal.pose.orientation.w = orientation_container.w;

        expected_result.x = goal.goal.pose.position.x;
        expected_result.y = goal.goal.pose.position.y;
        expected_result.z = goal.goal.pose.position.z;

        ROS_INFO("GoToTableAction: sending request");
        return true;
    }

    NodeStatus onResult(const ResultType& res) override {
        ROS_INFO("GoToTableAction: result received");
        Position3D go_to_table_result;
        go_to_table_result.x = res.end_position.pose.position.x;
        go_to_table_result.y = res.end_position.pose.position.y;
        go_to_table_result.z = res.end_position.pose.position.z;

        bool reached = check_goal_reached(res.end_position);

        if (reached) {
            setOutput<Position3D>("end_location", go_to_table_result);
            return NodeStatus::SUCCESS;
        }
        ROS_ERROR("GoToTableAction replied something unexpected: %d, %d, %d", static_cast<int>(go_to_table_result.x),
                  static_cast<int>(go_to_table_result.y), static_cast<int>(go_to_table_result.z));
        return NodeStatus::FAILURE;
    }

    virtual NodeStatus onFailedRequest(FailureCause failure) override {
        ROS_ERROR("GoToTableAction request failed %d", static_cast<int>(failure));
        return NodeStatus::FAILURE;
    }

    void halt() override {
        if (status() == NodeStatus::RUNNING) {
            ROS_WARN("GoToTableAction halted");
            BaseClass::halt();
        }
    }

private:
    Position3D expected_result;
};

#endif //EXPLAINER_BT_GO_TO_TABLE_H
