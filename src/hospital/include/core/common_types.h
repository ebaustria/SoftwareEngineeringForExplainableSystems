#ifndef HOSPITAL_COMMON_STRUCTS_H
#define HOSPITAL_COMMON_STRUCTS_H

#include <string_view>
#include <string>
#include <vector>
#include <behaviortree_cpp/bt_factory.h>
#include "gazebo_msgs/ModelStates.h"
#include "geometry_msgs/PoseStamped.h"
#include <unordered_set>


typedef std::shared_ptr<geometry_msgs::PoseStamped> PoseSharedPtr;
typedef std::shared_ptr<gazebo_msgs::ModelStates> ModelsSharedPtr;

static const std::unordered_set<std::string> patients({ "MalePatientBed_1", "ElderMalePatient_1", "ElderLadyPatient_2",
"ElderMalePatient_2", "ElderLadyPatient_1", "PatientFSit_1", "PatientWheelChair_1" });

struct Position3D {
    double x, y, z;
};

struct Orientation {
    double x, y, z, w;
};

namespace BT {
    template <> inline Position3D convertFromString(StringView str) {
        // We expect real numbers separated by semicolons
        auto parts = splitString(str, ';');
        if (parts.size() != 3) {
            throw RuntimeError("invalid input)");
        }
        else {
            Position3D output;
            output.x     = convertFromString<double>(parts[0]);
            output.y     = convertFromString<double>(parts[1]);
            output.z     = convertFromString<double>(parts[2]);
            return output;
        }
    }

    template <> inline Orientation convertFromString(StringView str) {
        // We expect real numbers separated by semicolons
        auto parts = splitString(str, ';');
        if (parts.size() != 4) {
            throw RuntimeError("invalid input)");
        }
        else {
            Orientation output;
            output.x     = convertFromString<double>(parts[0]);
            output.y     = convertFromString<double>(parts[1]);
            output.z     = convertFromString<double>(parts[2]);
            output.w     = convertFromString<double>(parts[3]);
            return output;
        }
    }
}

#endif //HOSPITAL_COMMON_STRUCTS_H
