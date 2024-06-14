#ifndef NAV_UTILS_H
#define NAV_UTILS_H

#include <tuple>
#include <ros/ros.h>
#include "tf/transform_listener.h"
#include "common_structs.h"
#include "geometry_msgs/Quaternion.h"
#include "gazebo_msgs/ModelStates.h"

struct NavData {
    NavData(Orientation o): orientation{o} {}
    virtual ~NavData() = 0;
    Orientation orientation;
};

struct ModelNavData : NavData {
    ModelNavData(Orientation orientation, double x, double y): NavData{orientation}, x_offset{x}, y_offset{y} { }
    double x_offset;
    double y_offset;
};

struct RoomNavData : NavData {
    RoomNavData(Orientation orientation, Position3D pos): NavData{orientation}, position{pos} { }
    Position3D position;
};

class NavUtil {
public:
    NavUtil() {
        _nav_data_map["OpScrubs_1"] = new ModelNavData({ 0.0, 0.0, 0.0, 1.0 }, -1.0, -1.0);
        _nav_data_map["OpScrubs_2"] = new ModelNavData({ 0.0, 0.0, 0.0, 1.0 }, -1.0, 0.0);
        _nav_data_map["OpScrubs_3"] = new ModelNavData({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0);
        _nav_data_map["OpScrubs_5"] = new ModelNavData({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.5);
        _nav_data_map["MaleVisitorOnPhone_1"] = new ModelNavData({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0);
        _nav_data_map["MaleVisitorSit_1"] = new ModelNavData({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 2.0);
        _nav_data_map["MaleVisitorSit_2"] = new ModelNavData({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0);
        _nav_data_map["FemaleVisitor_1"] = new ModelNavData({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0);
        _nav_data_map["FemaleVisitorSit_2"] = new ModelNavData({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0);
        _nav_data_map["MalePatientBed_1"] = new ModelNavData({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 2.0);
        _nav_data_map["ElderMalePatient_1"] = new ModelNavData({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0);
        _nav_data_map["ElderLadyPatient_2"] = new ModelNavData({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0);
        _nav_data_map["ElderMalePatient_2"] = new ModelNavData({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0);
        _nav_data_map["ElderLadyPatient_1"] = new ModelNavData({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0);
        _nav_data_map["PatientFSit_1"] = new ModelNavData({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0);
        _nav_data_map["PatientWheelChair_1"] = new ModelNavData({ 0.0, 0.0, 0.0, 1.0 }, -1.0, 0.0);
        _nav_data_map["VendingMachine_1"] = new ModelNavData({ 0.0, 0.0, 1.0, 1.0 }, 0.0, -1.0);
        _nav_data_map["VendingMachine_2"] = new ModelNavData({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 1.0);
        _nav_data_map["Toilet_1"] = new ModelNavData({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -1.0);
        _nav_data_map["Toilet_2"] = new ModelNavData({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 1.0);
        _nav_data_map["Toilet_3"] = new ModelNavData({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.2);
        _nav_data_map["Toilet_4"] = new ModelNavData({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0);
        _nav_data_map["Toilet_5"] = new ModelNavData({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.2);
        _nav_data_map["Toilet_6"] = new ModelNavData({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0);
        _nav_data_map["MopCart3_1"] = new ModelNavData({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -1.0);
    }
    ~NavUtil() {
        for (std::map<std::string, NavData*>::iterator it = _nav_data_map.begin(); it != _nav_data_map.end(); ++it) {
            delete it->second;
        }
    }
    static std::tuple<int, int> find_location_indices(std::shared_ptr<gazebo_msgs::ModelStates> model_states, std::string start_loc, std::string goal_loc);
    static std::string derive_position(std::shared_ptr<gazebo_msgs::ModelStates> model_states, std::string goal_name, int goal_index);
    static std::string position_string(std::string goal_name, geometry_msgs::Point& point);
    static std::string position_string(std::string goal_name);
    static std::string orientation_string(std::string goal_name);
private:
    inline static std::map<std::string, NavData*> _nav_data_map;
};

inline bool check_dim_proximity(double pos_dim, double goal_dim);
[[nodiscard]] bool check_goal_reached(const geometry_msgs::PoseStamped& current_pos, Position3D& goal);
[[nodiscard]] bool check_goal_reached(Position3D& current_pos, Position3D& goal);

double round_coord(double value);

Position3D convert_coords(Position3D& position);

#endif //NAV_UTILS_H