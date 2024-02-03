#ifndef EXPLAINER_BT_WORLD_STATE_H
#define EXPLAINER_BT_WORLD_STATE_H

#include <cstdint>

class WorldState {
public:
    WorldState() : is_carrying_object(false), unsearched_tables(2) {};

    void set_is_carrying_object(bool is_carrying);
    void table_searched();
    [[nodiscard]] uint8_t get_unsearched_tables() const;
    [[nodiscard]] bool get_is_carrying_object() const;
private:
    bool is_carrying_object;
    uint8_t unsearched_tables;
};

#endif //EXPLAINER_BT_WORLD_STATE_H
