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
        u32    result;
        bool   process_input;
    } static * _d2_state;

    inline void
    day_2_init(void) {

        if (!_d2_state) {
            _d2_state = (day_2_state*)aoc2026_stack_alloc(sizeof(day_2_state));
            assert(_d2_state);

            _d2_state->arena         = aoc2026_arena_alloc();
            _d2_state->input         = (cchar*)arena_push(_d2_state->arena,  INPUT_BUFFER_SIZE);
            _d2_state->process_input = false;
            _d2_state->save_point    = arena_save(_d2_state->arena);
        };

        assert(_d2_state->arena);
        assert(_d2_state->input);
    }

    inline void
    day_2_input(void) {
        
        const ImGuiInputTextFlags flags = ImGuiInputTextFlags_AllowTabInput;

        ImGui::InputTextMultiline(
            "##day_2_input",
            _d2_state->input,
            INPUT_BUFFER_SIZE,
            ImVec2(-FLT_MIN, ImGui::GetTextLineHeight() * 16),
            flags
        );

        if (ImGui::Button("Submit")) {
            _d2_state->process_input = true;
        }
    }

    inline void
    day_2_process_input(void) {

        if (!_d2_state->process_input) return;

        _d2_state->process_input = false;
        _d2_state->result        = 0;

        arena_revert(_d2_state->arena, _d2_state->save_point);
   
        u32 instr_prev = 'r';
        for (
            u32 i_instr = 0;
                i_instr < INPUT_BUFFER_SIZE;
              ++i_instr) {

            const cchar instr_curr = _d2_state->input[i_instr];
            if (instr_curr == '\0') break;
            
            u32 starting_position = -1;
            switch (instr_prev) {
                case(waypoint_e_red):    starting_position = 0; break;   
                case(waypoint_e_orange): starting_position = 1; break;
                case(waypoint_e_yellow): starting_position = 2; break;
                case(waypoint_e_green):  starting_position = 3; break; 
                case(waypoint_e_blue):   starting_position = 4; break;  
                case(waypoint_e_violet): starting_position = 5; break;
                default: break;
            }
            if (starting_position == -1) {
                _d2_state->result = 0;
                return;
            }

            u32 distance;
            if (instr_curr == instr_prev) {
                distance = 6;
            }
            else {
                for (
                    distance = 0;
                    distance < 5;
                    ++distance) { 

                    const u32   i_waypoint = (starting_position + distance) % 6;
                    const cchar waypoint   = waypoints[i_waypoint]; 

                    if (waypoint == instr_curr) break;
                }
            }

            instr_prev = instr_curr;
            _d2_state->result += distance;
        }

    }

    AOC2026_FUNC void
    day_2(
        bool& is_open) {

        const bool render_window = is_open && ImGui::Begin("Day 2: Fulminating Farmland", &is_open);
        if (!render_window) return; 

        day_2_init();
        day_2_input();
        day_2_process_input();

        ImGui::Text("%d", _d2_state->result);

        ImGui::End();
    }
};
