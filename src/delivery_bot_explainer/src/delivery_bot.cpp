#include <ros/ros.h>
#include <behaviortree_cpp/bt_factory.h>
#include <world_state.h>
#include <go_to_table.h>
#include <delivery_bot_explainer_msgs/InitService.h>
#include <delivery_bot_explainer_msgs/RequestOrder.h>


void move_to_goal(const ros::Publisher &pub_nav, const geometry_msgs::PoseStamped &goal) {
    ros::Rate loop_rate(5);
    int num = 0;

    while (ros::ok() && num < 10) {
        ROS_INFO("[DELIVERY_BOT] Moving to goal...");
        pub_nav.publish(goal);
        ros::spinOnce();
        ros::Duration(1.25).sleep();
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


int main(int argc, char **argv) {
    ros::init(argc, argv, "delivery_bot");
    ros::NodeHandle nh;
    ros::ServiceClient init_client = nh.serviceClient<delivery_bot_explainer_msgs::InitService>("init");
    ros::ServiceClient order_client = nh.serviceClient<delivery_bot_explainer_msgs::RequestOrder>("request_order");
    ros::Publisher pub_nav = nh.advertise<geometry_msgs::PoseStamped>("/move_base_simple/goal", 1000);
    ros::Subscriber pos_sub = nh.subscribe<geometry_msgs::PoseStamped>("robot_position", 1000,
        [&](const geometry_msgs::PoseStamped::ConstPtr& msg) {
            std::cout << "current x: " << std::to_string(msg->pose.position.x)
                      << " current y: " << std::to_string(msg->pose.position.y)
                      << " current z: " << std::to_string(msg->pose.position.z)
                      << std::endl;
    });
    ros::Rate loop_rate(5);

    // BT::BehaviorTreeFactory factory;
    // WorldState world_state;
    // factory.registerNodeType<GoToTable>("GoToTable");

    // BT::Tree main_tree = make_tree(factory);

    ROS_INFO("[DELIVERY_BOT] Ready to deliver objects");
    delivery_bot_explainer_msgs::InitService init_service;
    delivery_bot_explainer_msgs::RequestOrder order_service;

    init_client.waitForExistence();

    ROS_INFO("[DELIVERY_BOT] Requesting goal from nav_director...");
    if (init_client.call(init_service)) {
        ROS_INFO("[DELIVERY_BOT] Goal received. Moving to person A...");
        move_to_goal(pub_nav, init_service.response.goal);
    } else {
        ROS_ERROR("[DELIVERY_BOT] Failed to call service init");
        return 1;
    }

    ROS_INFO("[DELIVERY_BOT] Requesting order from person A...");
    if (order_client.call(order_service)) {
        ROS_INFO("[DELIVERY_BOT] Order received. Fetching %s for person A...",
                 order_service.response.item.data());
        geometry_msgs::PoseStamped goal = make_goal();
        move_to_goal(pub_nav, goal);
    } else {
        ROS_ERROR("[DELIVERY_BOT] Failed to call service request_order");
        return 1;
    }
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