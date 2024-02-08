#ifndef EXPLAINER_BT_COMMON_STRUCTS_H
#define EXPLAINER_BT_COMMON_STRUCTS_H

#include <string_view>
#include <string>
#include <vector>
#include <behaviortree_cpp/bt_factory.h>


using namespace BT;

enum ObjCategory {
    SNACK,
    BEVERAGE,
    OTHER
};

struct Object {
    std::string name;
    ObjCategory category;
};

struct Order {
    std::string recipient;
    Object object;
    bool delivered = false;
};

struct Table {
    uint8_t id;
    std::vector<Object> contents;
};

struct Position3D {
    double x, y, z;
};

struct Orientation {
    double x, y, z, w;
};

namespace BT {
    template <> inline ObjCategory convertFromString(StringView str) {
        std::string cat_string(str);
        int cat = std::stoi(cat_string);
        if (cat == 0) {
            return ObjCategory::SNACK;
        }
        if (cat == 1) {
            return ObjCategory::BEVERAGE;
        }
        return ObjCategory::OTHER;
    }

    template <> inline Object convertFromString(StringView str) {
        auto parts = splitString(str, ',');
        if (parts.size() != 2) {
            throw RuntimeError("invalid input)");
        } else {
            Object output;
            output.name         = convertFromString<std::string>(parts[0]);
            output.category     = convertFromString<ObjCategory>(parts[1]);
            return output;
        }
    }

    template <> inline std::vector<Object> convertFromString(StringView str) {
        std::vector<Object> objects;
        auto parts = splitString(str, ';');
        for (auto p : parts) {
            Object obj = convertFromString<Object>(p);
            objects.push_back(obj);
        }
        return objects;
    }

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

#endif //EXPLAINER_BT_COMMON_STRUCTS_H
