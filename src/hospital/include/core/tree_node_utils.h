#ifndef HOSPITAL_COMMON_UTILS_H
#define HOSPITAL_COMMON_UTILS_H

#include <string_view>
#include <charconv>
#include "behaviortree_cpp/bt_factory.h"
#include "ros/ros.h"
#include "knowledge_base/robot_state.h"
#include "knowledge_base/kb_types.h"

namespace BT {
    template <> inline ContaminationLevel convertFromString(StringView str) {
        if (str.length() != 2) {
            throw RuntimeError("invalid input length");
        }
        if (str == "0U") {
            return ContaminationLevel::clean;
        }
        if (str == "1U") {
            return ContaminationLevel::dirty;
        }
        if (str == "2U") {
            return ContaminationLevel::filthy;
        }
        throw RuntimeError("invalid input");
    }

    template <> inline RobotState convertFromString(StringView str) {
        auto parts = splitString(str, ';');
        if (parts.size() != 3) {
            throw RuntimeError("invalid input length");
        } else {
            RobotState output;

            for (auto part : parts) {
                auto key_val = splitString(part, '=');
                if (key_val[0] == "snacks") {
                    output.snacks(convertFromString<int>(key_val[1]));
                }
                if (key_val[0] == "meds") {
                    output.meds(convertFromString<int>(key_val[1]));
                }
                if (key_val[0] == "cleaning_supplies") {
                    output.cleaning_supplies(convertFromString<int>(key_val[1]));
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
            throw RuntimeError("invalid input length");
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
            throw RuntimeError("invalid input length");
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

void short_sleep();
void long_sleep();

#endif //HOSPITAL_COMMON_UTILS_H
