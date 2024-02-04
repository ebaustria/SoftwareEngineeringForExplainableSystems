#include <queue>
#include <ros/ros.h>
#include <behaviortree_cpp/bt_factory.h>
#include <world_state.h>
#include <go_to_table.h>
#include <delivery_bot_explainer_msgs/GoalService.h>
#include <delivery_bot_explainer_msgs/OrderService.h>


void move_to_goal(ros::Publisher& pub, std::queue<geometry_msgs::PoseStamped>& goal_queue) {
    int num = 0;
    ros::Rate loop_rate(5);

    while (ros::ok() && num < 10){
        pub.publish(goal_queue.front());
        ros::spinOnce();
        ros::Duration(0.5).sleep();
        loop_rate.sleep();
        num++;
    }
}

void call_goal_service(ros::ServiceClient& client,
                       delivery_bot_explainer_msgs::GoalService& service,
                       ros::Publisher& pub,
                       std::queue<geometry_msgs::PoseStamped>& goal_queue) {
    ROS_INFO("[DELIVERY_BOT] Requesting goal from nav_director...");
    // TODO Make this a try/catch or something
    if (client.call(service)) {
        ROS_INFO("[DELIVERY_BOT] Goal received. Moving to %s...", service.request.person.data());
        goal_queue.push(service.response.goal);
        move_to_goal(pub, goal_queue);
    } else {
        ROS_ERROR("[DELIVERY_BOT] Failed to call goal service");
    }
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
    if (!current_pos) {
        return false;
    }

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

    ros::ServiceClient goal_client = nh.serviceClient<delivery_bot_explainer_msgs::GoalService>("init");
    ros::ServiceClient order_client = nh.serviceClient<delivery_bot_explainer_msgs::OrderService>("order_service");
    ros::Publisher pub_nav = nh.advertise<geometry_msgs::PoseStamped>("/move_base_simple/goal", 1000);

    ROS_INFO("[DELIVERY_BOT] Ready to deliver objects");
    delivery_bot_explainer_msgs::GoalService goal_service;
    delivery_bot_explainer_msgs::OrderService order_service;
    goal_service.request.person = "person_a";
    order_service.request.person = "person_a";

    goal_client.waitForExistence();
    order_client.waitForExistence();
    call_goal_service(goal_client, goal_service, pub_nav, goal_queue);

    ros::Subscriber pos_sub = nh.subscribe<geometry_msgs::PoseStamped>("robot_position", 1000,
        [&](const geometry_msgs::PoseStamped::ConstPtr& msg) {
            robot_position = msg;
    });

    ros::Timer timer = nh.createTimer(ros::Duration(0.25), [&](
            const ros::TimerEvent &event){
        if (!goal_queue.empty() && !at_goal) {
            at_goal = check_goal_reached(robot_position, goal_queue.front());
            return;
        }
        if (at_goal) {
            goal_queue.pop();

            ROS_INFO("[DELIVERY_BOT] Requesting order from nav_director...");
            if (order_client.call(order_service)) {
                ROS_INFO("[DELIVERY_BOT] Order received. Fetching %s for %s...", order_service.response.item.data(), order_service.request.person.data());
            } else {
                ROS_ERROR("[DELIVERY_BOT] Failed to call order service");
            }

            if (goal_service.request.person == "person_a") {
                goal_service.request.person = "person_b";
                order_service.request.person = "person_b";
                call_goal_service(goal_client, goal_service, pub_nav, goal_queue);
            } else {
                // Do something
            }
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