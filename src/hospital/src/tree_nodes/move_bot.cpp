#include "tree_nodes/move_bot.h"

MoveBot::MoveBot(ros::NodeHandle& handle, const std::string& name, const NodeConfiguration & conf) : RosActionNode<hospital_msgs::MoveRobotAction>(handle, name, conf) {}

PortsList MoveBot::providedPorts() {
    return {
        InputPort<Position3D>("goal"),
        InputPort<Orientation>("orientation"),
        OutputPort<Position3D>("end_location")
    };
}

bool MoveBot::sendGoal(GoalType& goal) {
    Position3D goal_container{};
    Orientation orientation_container{};
    KnowledgeBase::set_current_subtask(this);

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

    ROS_INFO("MoveBotAction: sending request");
    return true;
}

NodeStatus MoveBot::onResult(const ResultType& res) {
    ROS_INFO("MoveBotAction: result received");
    Position3D move_bot_result{};
    move_bot_result.x = res.end_position.pose.position.x;
    move_bot_result.y = res.end_position.pose.position.y;
    move_bot_result.z = res.end_position.pose.position.z;

    setOutput<Position3D>("end_location", move_bot_result);
    return NodeStatus::SUCCESS;

    ROS_ERROR("MoveBotAction replied something unexpected: %d, %d, %d", static_cast<int>(move_bot_result.x),
                static_cast<int>(move_bot_result.y), static_cast<int>(move_bot_result.z));
    return NodeStatus::FAILURE;
}

NodeStatus MoveBot::onFailedRequest(FailureCause failure) {
    ROS_ERROR("MoveBotAction request failed %d", static_cast<int>(failure));
    KnowledgeBase::set_failure_reason(static_cast<FailureReason>(failure));
    return NodeStatus::FAILURE;
}

void MoveBot::halt() {
    if (status() == NodeStatus::RUNNING) {
        ROS_WARN("MoveBotAction halted");
        BaseClass::halt();
    }
}
