#include <queue>
#include <ros/ros.h>
#include <behaviortree_cpp/bt_factory.h>
#include <world_state.h>
#include <go_to_table.h>
#include <delivery_bot_explainer_msgs/InitService.h>
#include <delivery_bot_explainer_msgs/Order.h>


void move_to_goal(const ros::Publisher &pub_nav, const geometry_msgs::PoseStamped &goal) {
    ros::Rate loop_rate(5);
    int num = 0;

    while (ros::ok() && num < 10) {
        ROS_INFO("[DELIVERY_BOT] Moving to goal...");
        pub_nav.publish(goal);
        ros::spinOnce();
        loop_rate.sleep();
        num++;
    }
}

geometry_msgs::PoseStamped  make_goal() {
    geometry_msgs::PoseStamped goal;
    goal.header.stamp = ros::Time::now();
    goal.header.frame_id = "map";

    goal.pose.position.x = -1.91;
    goal.pose.position.y = -0.53;
    goal.pose.position.z = 0.0;

    goal.pose.orientation.x = 0.0;
    goal.pose.orientation.y = 0.0;
    goal.pose.orientation.z = -0.62;
    goal.pose.orientation.w = 0.78;

    return goal;
}

/*
BT::Tree make_tree(BT::BehaviorTreeFactory& factory) {
    std::string search_directory = "../../explainer_bt";

    using std::filesystem::directory_iterator;

    for (auto const& entry : directory_iterator(search_directory)) {
        if (entry.path().extension() == ".xml") {
            factory.registerBehaviorTreeFromFile(entry.path().string());
        }
    }

    auto tree = factory.createTreeFromFile(search_directory + "/behavior_tree.xml");

    return tree;
}
 */

inline bool check_dim_proximity(double pos_dim, double goal_dim) {
    return abs(pos_dim - goal_dim) < 0.15;
}

bool check_goal_reached(const boost::shared_ptr<geometry_msgs::PoseStamped const>& current_pos,
                        const geometry_msgs::PoseStamped& goal) {
    bool x_reached = check_dim_proximity(current_pos->pose.position.x, goal.pose.position.x);
    bool y_reached = check_dim_proximity(current_pos->pose.position.y, goal.pose.position.y);
    bool z_reached = check_dim_proximity(current_pos->pose.position.z, goal.pose.position.z);

    return x_reached && y_reached && z_reached;
}

int main(int argc, char **argv) {
    ros::init(argc, argv, "delivery_bot");
    ros::NodeHandle nh;
    boost::shared_ptr<geometry_msgs::PoseStamped const> robot_position;
    std::queue<geometry_msgs::PoseStamped> goal_queue;
    bool at_goal = false;

    ros::ServiceClient init_client = nh.serviceClient<delivery_bot_explainer_msgs::InitService>("init");
    ros::Publisher pub_nav = nh.advertise<geometry_msgs::PoseStamped>("/move_base_simple/goal", 1000);

    ROS_INFO("[DELIVERY_BOT] Ready to deliver objects");
    delivery_bot_explainer_msgs::InitService init_service;

    init_client.waitForExistence();

    ROS_INFO("[DELIVERY_BOT] Requesting goal from nav_director...");
    if (init_client.call(init_service)) {
        ROS_INFO("[DELIVERY_BOT] Goal received. Moving to person A...");
        goal_queue.push(init_service.response.goal);
        move_to_goal(pub_nav, goal_queue.front());
    } else {
        ROS_ERROR("[DELIVERY_BOT] Failed to call service init");
        return 1;
    }

    ros::Subscriber pos_sub = nh.subscribe<geometry_msgs::PoseStamped>("robot_position", 1000,
        [&](const geometry_msgs::PoseStamped::ConstPtr& msg) {
            robot_position = msg;
    });
    ros::Subscriber order_sub = nh.subscribe<delivery_bot_explainer_msgs::Order>("receive_order", 1000,
            [&](const delivery_bot_explainer_msgs::Order::ConstPtr& msg) {
                ROS_INFO("[DELIVERY_BOT] Order received. Fetching %s for person A...", msg->item.data());
            if (!goal_queue.empty() && !at_goal) {
                at_goal = check_goal_reached(robot_position, goal_queue.front());
            }
    });
    ros::Rate loop_rate(5);

    ros::Timer timer = nh.createTimer(ros::Duration(0.25), [&](
            const ros::TimerEvent &event){
        if (at_goal) {
            geometry_msgs::PoseStamped new_goal = make_goal();
            goal_queue.push(new_goal);
            goal_queue.pop();
            move_to_goal(pub_nav, goal_queue.front());
            at_goal = false;
        }
    });

    // BT::BehaviorTreeFactory factory;
    // WorldState world_state;
    // factory.registerNodeType<GoToTable>("GoToTable");

    // BT::Tree main_tree = make_tree(factory);

/*
    BT::NodeStatus status = main_tree.tickOnce();
    std::cout << "--- status: " << toStr(status) << "\n\n";

    while (status == BT::NodeStatus::RUNNING) {
        main_tree.sleep(std::chrono::milliseconds(100));

        status = main_tree.tickOnce();
        std::cout << "--- status: " << toStr(status) << "\n\n";
    }
*/
    ros::spin();
    return 0;
}