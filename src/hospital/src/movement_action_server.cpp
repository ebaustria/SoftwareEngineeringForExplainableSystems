#include <ros/ros.h>
#include <actionlib/server/simple_action_server.h>
#include <actionlib/client/simple_action_client.h>
#include <hospital_msgs/MoveRobotAction.h>
#include <move_base_msgs/MoveBaseAction.h>

#include <utility>

typedef actionlib::SimpleActionClient<move_base_msgs::MoveBaseAction> MoveBaseClient;

// Code inspeired by
// http://wiki.ros.org/actionlib_tutorials/Tutorials/SimpleActionServer%28ExecuteCallbackMethod%29
class MoveBotServer {
protected:

    ros::NodeHandle nh_;
    // NodeHandle instance must be created before this line. Otherwise strange error occurs.
    actionlib::SimpleActionServer<hospital_msgs::MoveRobotAction> server_;
    std::string action_name_;
    // create messages that are used to published feedback/result
    hospital_msgs::MoveRobotFeedback feedback_;
    hospital_msgs::MoveRobotResult result_;

    boost::shared_ptr<geometry_msgs::PoseStamped const> bot_position;

public:

    MoveBotServer(const std::string& name) :
            server_(nh_, name, boost::bind(&MoveBotServer::executeCB, this, _1), false),
            action_name_(name) {
        server_.start();
    }

    ~MoveBotServer(void) {}

    void update_bot_position(boost::shared_ptr<geometry_msgs::PoseStamped const> current_pos) {
        bot_position = std::move(current_pos);
    }

    void executeCB(const hospital_msgs::MoveRobotGoalConstPtr &goal) {
        ros::Rate loop_rate(5);
        MoveBaseClient ac("move_base", true);

        //wait for the action server to come up
        while (!ac.waitForServer(ros::Duration(5.0))) {
            ROS_INFO("[MOVEMENT_ACTION_SERVER] Waiting for the move_base action server to come up");
        }

        move_base_msgs::MoveBaseGoal move_goal;

        move_goal.target_pose.header = goal->goal.header;
        move_goal.target_pose.pose = goal->goal.pose;

        ac.sendGoal(move_goal);

        if (!bot_position) {
            ros::Duration(0.2).sleep();
        }

        bool preempted = false;
        bool reached = false;

        // check periodically for preemption
        while (!reached) {
            feedback_.current_position = *bot_position;
            server_.publishFeedback(feedback_);

            if (server_.isPreemptRequested() || !ros::ok()) {
                ROS_INFO("[MOVEMENT_ACTION_SERVER] %s: Preempted", action_name_.c_str());
                // set the action state to preempted
                server_.setPreempted();
                preempted = true;
                break;
            }

            actionlib::SimpleClientGoalState current_state = ac.getState();

            if (current_state == actionlib::SimpleClientGoalState::ABORTED ||
                current_state == actionlib::SimpleClientGoalState::REJECTED) {
                ROS_ERROR("[MOVEMENT_ACTION_SERVER] An error has occurred while attempting to move to a goal!");
                break;
            }
            if (current_state == actionlib::SimpleClientGoalState::SUCCEEDED) {
                reached = true;
            }
            ros::Duration take_break(0.010);
            take_break.sleep();
        }

        if (!preempted) {
            result_.end_position = *bot_position;
            ROS_INFO("[MOVEMENT_ACTION_SERVER] %s: Succeeded", action_name_.c_str());
            server_.setSucceeded(result_);
        }
        else {
            ROS_WARN("[MOVEMENT_ACTION_SERVER] %s: Preempted", action_name_.c_str());
        }
    }
};


int main (int argc, char **argv) {
    ros::init(argc, argv, "movement_action_server");
    ros::NodeHandle n;
    MoveBotServer move_bot_server("move_bot");

    ros::Subscriber pos_sub = n.subscribe<geometry_msgs::PoseStamped>("robot_position", 1000,
        [&](const geometry_msgs::PoseStamped::ConstPtr& msg) {
            move_bot_server.update_bot_position(msg);
        });

    ros::spin();

    return 0;
}
