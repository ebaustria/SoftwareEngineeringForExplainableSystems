#include <ros/ros.h>
#include <behaviortree_cpp/bt_factory.h>
#include <geometry_msgs/PoseStamped.h>
#include "tree_nodes/move_bot.h"
#include "tree_nodes/scan_table.h"
#include "tree_nodes/pick_up_object.h"
#include "tree_nodes/pick_up_substitute.h"
#include "tree_nodes/check_unsearched_tables.h"
#include "tree_nodes/give_object.h"
#include "tree_nodes/explain_contrast.h"
#include <tree_loader.h>

using namespace BT;

int main(int argc, char **argv) {
    ros::init(argc, argv, "bt_node");
    ros::NodeHandle nh;
    ros::Publisher pub_contrast = nh.advertise<delivery_bot_explainer_msgs::ContrastExplanation>("explanations", 1000);
    std::shared_ptr<Object> picked_object = std::make_shared<Object>();
    Object pringles { "pringles", ObjCategory::SNACK };
    Object fanta { "fanta", ObjCategory::BEVERAGE };

    BehaviorTreeFactory factory;
    UnsearchedTableChecker unsearched_table_checker;

    RegisterRosAction<MoveBot>(factory, "GoToTable", nh);
    RegisterRosAction<MoveBot>(factory, "GoToHuman", nh);
    factory.registerNodeType<ScanTable>("ScanTable");
    factory.registerNodeType<PickUpObject>("PickUpObject", std::ref(picked_object));
    factory.registerNodeType<PickUpSubstitute>("PickUpSubstitute", std::ref(picked_object));
    factory.registerNodeType<GiveObject>("GiveObject", std::ref(picked_object));
    factory.registerNodeType<ExplainContrast>("ExplainContrastObjA", std::ref(fanta), std::ref(picked_object),
                                              std::ref(pub_contrast));
    factory.registerNodeType<ExplainContrast>("ExplainContrastObjB", std::ref(pringles),
                                              std::ref(picked_object), std::ref(pub_contrast));
    factory.registerSimpleCondition("CheckUnsearchedTables", [&](TreeNode&){ return unsearched_table_checker.check(); });
    factory.registerSimpleCondition("CheckObjectARetrieved",
        [&picked_object, &fanta](TreeNode&){
        if (!picked_object) {
            return NodeStatus::FAILURE;
        }
        if (picked_object->name == fanta.name && picked_object->category == fanta.category) {
            std::cout << "Fanta has been picked!" << std::endl;
            return NodeStatus::SUCCESS;
        }
        return NodeStatus::FAILURE;
    });
    factory.registerSimpleCondition("CheckObjectBRetrieved",
    [&picked_object, &pringles](TreeNode&){
        if (!picked_object) {
            return NodeStatus::FAILURE;
        }
        if (picked_object->name == pringles.name && picked_object->category == pringles.category) {
            std::cout << "Pringles have been picked!" << std::endl;
            return NodeStatus::SUCCESS;
        }
        return NodeStatus::FAILURE;
    });
    factory.registerSimpleCondition("CheckObjectADelivered",
    [&picked_object, &fanta](TreeNode&){
        if (picked_object->name == fanta.name && picked_object->category == fanta.category) {
            std::cout << "Fanta has been delivered!" << std::endl;
            picked_object = std::make_shared<Object>();
            std::cout << "New picked object: " << picked_object << std::endl;
            return NodeStatus::SUCCESS;
        }
        return NodeStatus::FAILURE;
    });
    factory.registerSimpleCondition("CheckObjectBDelivered",
    [&picked_object, &pringles](TreeNode&){
        if (picked_object->name == pringles.name && picked_object->category == pringles.category) {
            std::cout << "Pringles have been delivered!" << std::endl;
            picked_object = std::make_shared<Object>();
            std::cout << "New picked object: " << picked_object << std::endl;
            return NodeStatus::SUCCESS;
        }
        return NodeStatus::FAILURE;
    });

    auto main_tree = TreeLoader::create_tree(factory);

    NodeStatus status = NodeStatus::IDLE;

    while (ros::ok() && (status == NodeStatus::IDLE || status == NodeStatus::RUNNING)) {
        ros::spinOnce();
        status = main_tree.tickOnce();
        std::cout << status << std::endl;
        ros::Duration sleep_time(0.01);
        sleep_time.sleep();
    }

    return 0;
}