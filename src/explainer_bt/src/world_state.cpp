#include "world_state.h"

void WorldState::set_is_carrying_object(bool is_carrying) {
    is_carrying_object = is_carrying;
}

bool WorldState::get_is_carrying_object() const {
    return is_carrying_object;
}

void WorldState::table_searched() {
    --unsearched_tables;
}

uint8_t WorldState::get_unsearched_tables() const {
    return unsearched_tables;
}
