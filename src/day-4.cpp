#pragma once

#include "aoc2026.hpp"

namespace aoc2026 {

    struct day_4_state {
        arena* arena;
        cchar* input;
        u32    save_point;
        u32    result;
        bool   process_input;
    } static * _d4_state;

    inline void
    day_4_init(void) {

        if (!_d4_state) {
            _d4_state = (day_4_state*)aoc2026_stack_alloc(sizeof(day_4_state));
            assert(_d4_state);

            _d4_state->arena         = aoc2026_arena_alloc();
            _d4_state->input         = (cchar*)arena_push(_d4_state->arena,  INPUT_BUFFER_SIZE);
            _d4_state->process_input = false;
            _d4_state->save_point    = arena_save(_d4_state->arena);
        };

        assert(_d4_state->arena);
        assert(_d4_state->input);
    }

    inline void
    day_4_input(void) {
        
        const ImGuiInputTextFlags flags = ImGuiInputTextFlags_AllowTabInput;


        ImGui::InputTextMultiline(
            "##day_4_input",
            _d4_state->input,
            INPUT_BUFFER_SIZE,
            ImVec2(-FLT_MIN, ImGui::GetTextLineHeight() * 16),
            flags
        );

        if (ImGui::Button("Submit")) {
            _d4_state->process_input = true;
        }
    }

    inline void
    day_4_process_input(void) {

        if (!_d4_state->process_input) return;

        arena_revert(_d4_state->arena, _d4_state->save_point);
        
        _d4_state->process_input = false;
        _d4_state->result        = 0;

    }


    AOC2026_FUNC void
    day_4(
        bool& is_open) {

        const bool render_window = is_open && ImGui::Begin("Day 4: Perilous Pier", &is_open);
        if (!render_window) return; 

        day_4_init();
        day_4_input();
        day_4_process_input();

        ImGui::Text("%d", _d4_state->result);


        ImGui::End();
    }
};
