#include <ros/ros.h>
#include <actionlib/server/simple_action_server.h>
#include <delivery_bot_explainer_msgs/MoveRobotAction.h>

#include <utility>

// Code inspeired by
// http://wiki.ros.org/actionlib_tutorials/Tutorials/SimpleActionServer%28ExecuteCallbackMethod%29
class MoveBotServer {
protected:

    ros::NodeHandle nh_;
    // NodeHandle instance must be created before this line. Otherwise strange error occurs.
    actionlib::SimpleActionServer<delivery_bot_explainer_msgs::MoveRobotAction> server_;
    std::string action_name_;
    // create messages that are used to published feedback/result
    delivery_bot_explainer_msgs::MoveRobotFeedback feedback_;
    delivery_bot_explainer_msgs::MoveRobotResult result_;

    boost::shared_ptr<geometry_msgs::PoseStamped const> bot_position;
    ros::Publisher pub;

public:

    MoveBotServer(const std::string& name, ros::Publisher& pub_nav) :
            server_(nh_, name, boost::bind(&MoveBotServer::executeCB, this, _1), false),
            action_name_(name) {
        server_.start();
        pub = pub_nav;
    }

    ~MoveBotServer(void) {}

    void update_bot_position(boost::shared_ptr<geometry_msgs::PoseStamped const> current_pos) {
        bot_position = std::move(current_pos);
    }

    static inline bool check_dim_proximity(double pos_dim, double goal_dim) {
        return abs(pos_dim - goal_dim) < 0.15;
    }

    static bool check_goal_reached(const boost::shared_ptr<geometry_msgs::PoseStamped const>& current_pos,
                            const geometry_msgs::PoseStamped& goal) {
        if (!current_pos) {
            return false;
        }

        geometry_msgs::PoseStamped current = *current_pos;

        bool x_reached = check_dim_proximity(current.pose.position.x, goal.pose.position.x);
        bool y_reached = check_dim_proximity(current.pose.position.y, goal.pose.position.y);
        bool z_reached = check_dim_proximity(current.pose.position.z, goal.pose.position.z);

        return x_reached && y_reached && z_reached;
    }

    void executeCB(const delivery_bot_explainer_msgs::MoveRobotGoalConstPtr &goal) {
        int num = 0;
        ros::Rate loop_rate(5);

        while (ros::ok() && num < 14) {
            pub.publish(goal->goal);
            ros::spinOnce();
            ros::Duration(0.5).sleep();
            loop_rate.sleep();
            num++;
        }

        if (!bot_position) {
            ros::Duration(0.2).sleep();
        }

        feedback_.current_position = *bot_position;
        server_.publishFeedback(feedback_);

        bool preempted = false;
        bool reached = false;

        // check periodically for preemption
        while (!reached) {
            if (server_.isPreemptRequested() || !ros::ok()) {
                ROS_INFO("%s: Preempted", action_name_.c_str());
                // set the action state to preempted
                server_.setPreempted();
                preempted = true;
                break;
            }

            reached = check_goal_reached(bot_position, goal->goal);
            ros::Duration take_break(0.010);
            take_break.sleep();
        }

        if (!preempted) {
            result_.end_position = *bot_position;
            ROS_INFO("%s: Succeeded", action_name_.c_str());
            server_.setSucceeded(result_);
        }
        else {
            ROS_WARN("%s: Preempted", action_name_.c_str());
        }
    }
};


int main (int argc, char **argv) {
    ros::init(argc, argv, "movement_action_server");
    ros::NodeHandle n;
    ros::Publisher pub_nav = n.advertise<geometry_msgs::PoseStamped>("/move_base_simple/goal", 1000);
    MoveBotServer move_bot_server("move_bot", pub_nav);

    ros::Subscriber pos_sub = n.subscribe<geometry_msgs::PoseStamped>("robot_position", 1000,
        [&](const geometry_msgs::PoseStamped::ConstPtr& msg) {
            move_bot_server.update_bot_position(msg);
        });

    ros::spin();

    return 0;
}
