```
roslaunch tiago_2dnav_gazebo tiago_navigation.launch public_sim:=true map:=<PATH_TO>/se4es_project/src/tutorial_se4es_XHRI/tiago_maps/configurations/tutorial_map world:=SE4ES_tutorial
rosrun delivery_bot_explainer nav_director
rosrun delivery_bot_explainer delivery_bot
rosrun explainer_bt movement_action_server
rosrun explainer_bt bt_node
```