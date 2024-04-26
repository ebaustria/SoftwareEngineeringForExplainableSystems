#ifndef EXPLAINER_BT_WORLD_STATE_H
#define EXPLAINER_BT_WORLD_STATE_H

#include <cstdint>
#include <string>
#include <vector>

class WorldState {
enum ObjCategory { SNACK, BEVERAGE, OTHER };
struct Object { std::string name; ObjCategory category; };
struct Table { uint8_t id; std::vector<Object> contents; };

public:
    WorldState() : is_carrying_object(false), unsearched_tables(2) {
        std::vector<Object> t1_items;
        std::vector<Object> t2_items;

        Object pringles = { "pringles", ObjCategory::SNACK };
        Object chips = { "chips", ObjCategory::SNACK };

        t1_items.push_back(pringles);
        t1_items.push_back(chips);

        Object cola = { "cola", ObjCategory::BEVERAGE };

        t2_items.push_back(cola);

        table_1 = { 1, t1_items };
        table_2 = { 2, t2_items };
    };

    void set_is_carrying_object(bool is_carrying);
    void table_searched();
    [[nodiscard]] uint8_t get_unsearched_tables() const;
    [[nodiscard]] bool get_is_carrying_object() const;

private:
    bool is_carrying_object;
    uint8_t unsearched_tables;
    Table table_1;
    Table table_2;
};

#endif //EXPLAINER_BT_WORLD_STATE_H
