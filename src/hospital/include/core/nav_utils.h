#ifndef NAV_UTILS_H
#define NAV_UTILS_H

#include <tuple>
#include <ros/ros.h>
#include "tf/transform_listener.h"
#include "core/knowledge_base.h"
#include "geometry_msgs/Quaternion.h"

struct NavData {
    NavData(Orientation o): orientation{o} {}
    virtual ~NavData() { }
    Orientation orientation;
};

struct ModelNavData : public NavData {
    ModelNavData(Orientation o, double x, double y): NavData{o}, x_offset{x}, y_offset{y} { }
    double x_offset;
    double y_offset;
};

struct RoomNavData : public NavData {
    RoomNavData(Orientation o, Position3D pos): NavData{o}, position{pos} { }
    Position3D position;
};

class NavUtil {
public:
    ~NavUtil() {
        for (std::map<std::string, NavData*>::iterator it = _nav_data_map.begin(); it != _nav_data_map.end(); ++it) {
            delete it->second;
        }
    }

    static std::string state_string(RobotState* state);
    static int find_location_index(ModelsSharedPtr model_states, std::string location);
    static std::tuple<int, int> find_location_indices(ModelsSharedPtr model_states, std::string start_loc, std::string goal_loc);
    static std::string derive_position(ModelsSharedPtr model_states, std::string goal_name, int goal_index);
    static std::string position_string(std::string goal_name, geometry_msgs::Point& point);
    static std::string position_string(std::string goal_name);
    static std::string orientation_string(std::string goal_name);
private:
    static std::map<std::string, NavData*> create_map() {
        std::map<std::string, NavData*> nav_map;
        nav_map["OpScrubs_1"] = new ModelNavData({ 0.0, 0.0, 0.0, 1.0 }, -1.0, -1.0);
        nav_map["OpScrubs_2"] = new ModelNavData({ 0.0, 0.0, 0.0, 1.0 }, -1.0, 0.0);
        nav_map["OpScrubs_3"] = new ModelNavData({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0);
        nav_map["OpScrubs_5"] = new ModelNavData({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.5);
        nav_map["MaleVisitorOnPhone_1"] = new ModelNavData({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0);
        nav_map["MaleVisitorSit_1"] = new ModelNavData({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 2.0);
        nav_map["MaleVisitorSit_2"] = new ModelNavData({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0);
        nav_map["FemaleVisitor_1"] = new ModelNavData({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0);
        nav_map["FemaleVisitorSit_2"] = new ModelNavData({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0);
        nav_map["MalePatientBed_1"] = new ModelNavData({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 2.0);
        nav_map["ElderMalePatient_1"] = new ModelNavData({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0);
        nav_map["ElderLadyPatient_2"] = new ModelNavData({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0);
        nav_map["ElderMalePatient_2"] = new ModelNavData({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0);
        nav_map["ElderLadyPatient_1"] = new ModelNavData({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -2.0);
        nav_map["PatientFSit_1"] = new ModelNavData({ 0.0, 0.0, 1.0, 0.0 }, 1.0, 0.0);
        nav_map["PatientWheelChair_1"] = new ModelNavData({ 0.0, 0.0, 0.0, 1.0 }, -1.0, 0.0);
        nav_map["VendingMachine_1"] = new ModelNavData({ 0.0, 0.0, 1.0, 1.0 }, 0.0, -1.0);
        nav_map["VendingMachine_2"] = new ModelNavData({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 1.0);
        nav_map["Toilet_1"] = new ModelNavData({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -1.0);
        nav_map["Toilet_2"] = new ModelNavData({ 0.0, 0.0, -0.7, 0.7 }, 0.0, 1.0);
        nav_map["Toilet_3"] = new ModelNavData({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.2);
        nav_map["Toilet_4"] = new ModelNavData({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0);
        nav_map["Toilet_5"] = new ModelNavData({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.2);
        nav_map["Toilet_6"] = new ModelNavData({ 0.0, 0.0, 0.0, 1.0 }, -2.0, 0.0);
        nav_map["MopCart3_1"] = new ModelNavData({ 0.0, 0.0, 0.7, 0.7 }, 0.0, -1.0);
        nav_map["Room_A"] = new RoomNavData({ 0.0, 0.0, -0.7, 0.7 }, { -19.1375, -7.1229, 0.0 });
        nav_map["Room_B"] = new RoomNavData({ 0.0, 0.0 -0.7, 0.7 }, { -33.084, -7.04748, 0.0 });
        nav_map["Room_C"] = new RoomNavData({ 0.0, 0.0, 1.0, 0.0 }, { -36.8394, -4.34988, 0.0 });
        nav_map["Room_D"] = new RoomNavData({ 0.0, 0.0, 0.7, 0.7 }, { -34.6746, 8.20617, 0.0 });
        nav_map["Room_E"] = new RoomNavData({ 0.0, 0.0, 0.7, 0.7 }, { -32.785, 8.10384, 0.0 });
        nav_map["Room_F"] = new RoomNavData({ 0.0, 0.0, 0.7, 0.7 }, { -18.9124, 8.0539, 0.0 });

        return nav_map;
    }
    inline static std::map<std::string, NavData*> _nav_data_map = create_map();
};

inline bool check_dim_proximity(double pos_dim, double goal_dim);
[[nodiscard]] bool check_goal_reached(const geometry_msgs::PoseStamped& current_pos, Position3D& goal);
[[nodiscard]] bool check_goal_reached(Position3D& current_pos, Position3D& goal);

double round_coord(double value);

Position3D convert_coords(Position3D& position);

#endif //NAV_UTILS_H