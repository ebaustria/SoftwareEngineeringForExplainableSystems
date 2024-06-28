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

enum PatientRequest { nurse, snack, medication, none };

struct State {
    int snacks, meds, cleaning_supplies;
};

struct CheckPatientConfig {
    State state;
    PatientRequest request;
    std::string patient_name;
};

struct CleanRoomConfig {
    State state;
    std::string room_name;
    bool is_dirty;
};

struct Position3D {
    double x, y, z;
};

struct Orientation {
    double x, y, z, w;
};

namespace BT {
    template <> inline State convertFromString(StringView str) {
        auto parts = splitString(str, ';');
        if (parts.size() != 3) {
            throw RuntimeError("invalid input");
        } else {
            State output;

            for (auto part : parts) {
                auto key_val = splitString(part, '=');
                if (key_val[0] == "snacks") {
                    output.snacks = convertFromString<int>(key_val[1]);
                }
                if (key_val[0] == "meds") {
                    output.meds = convertFromString<int>(key_val[1]);
                }
                if (key_val[0] == "cleaning_supplies") {
                    output.cleaning_supplies = convertFromString<int>(key_val[1]);
                }
            }

            return output;
        }
    }

    template <> inline PatientRequest convertFromString(StringView str) {
        if (str == "0") {
            return PatientRequest::nurse;
        }
        if (str == "1") {
            return PatientRequest::snack;
        }
        if (str == "2") {
            return PatientRequest::medication;
        }
        if (str == "3") {
            return PatientRequest::none;
        }
        throw RuntimeError("invalid input");
    }

    template <> inline Position3D convertFromString(StringView str) {
        // We expect real numbers separated by semicolons
        auto parts = splitString(str, ';');
        if (parts.size() != 3) {
            throw RuntimeError("invalid input");
        } else {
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
            throw RuntimeError("invalid input");
        } else {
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
