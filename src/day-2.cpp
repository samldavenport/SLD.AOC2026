#pragma once

#include "aoc2026.hpp"

namespace aoc2026 {

    enum waypoint_e {
        waypoint_e_red    = 'r',
        waypoint_e_orange = 'o',
        waypoint_e_yellow = 'y',
        waypoint_e_green  = 'g',
        waypoint_e_blue   = 'b',
        waypoint_e_violet = 'v'
    };

    static const u32 waypoints[] = {
       waypoint_e_red,
       waypoint_e_orange,
       waypoint_e_yellow,
       waypoint_e_green,
       waypoint_e_blue,
       waypoint_e_violet
    };

    struct day_2_state {
        arena* arena;
        cchar* input;
        u32    save_point;
        bool   process_input;
    } static * _d2_state;

    inline void
    day_2_init(void) {

    }

    AOC2026_FUNC void
    day_2(
        bool& is_open) {

    }
};
