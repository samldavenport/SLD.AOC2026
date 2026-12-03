#pragma once

#include "aoc2026.hpp"

namespace aoc2026 {

    struct day_3_state {
        arena* arena;
        cchar* input;
        u32    save_point;
        u32    result;
        bool   process_input;
    } static * _d3_state;

    inline void
    day_3_init(void) {

        if (!_d3_state) {
            _d3_state = (day_3_state*)aoc2026_stack_alloc(sizeof(day_3_state));
            assert(_d3_state);

            _d3_state->arena         = aoc2026_arena_alloc();
            _d3_state->input         = (cchar*)arena_push(_d3_state->arena,  INPUT_BUFFER_SIZE);
            _d3_state->process_input = false;
            _d3_state->save_point    = arena_save(_d3_state->arena);
        };

        assert(_d3_state->arena);
        assert(_d3_state->input);
    }

    inline void
    day_3_input(void) {
        
        const ImGuiInputTextFlags flags = ImGuiInputTextFlags_AllowTabInput;

        ImGui::InputTextMultiline(
            "##day_3_input",
            _d3_state->input,
            INPUT_BUFFER_SIZE,
            ImVec2(-FLT_MIN, ImGui::GetTextLineHeight() * 16),
            flags
        );

        if (ImGui::Button("Submit")) {
            _d3_state->process_input = true;
        }
    }

    inline void
    day_3_process_input(void) {

        if (!_d3_state->process_input) return;

        _d3_state->process_input = false;
        _d3_state->result        = 0;

        arena_revert(_d3_state->arena, _d3_state->save_point);
    }

    AOC2026_FUNC void
    day_3(
        bool& is_open) {

        const bool render_window = is_open && ImGui::Begin("Day 3: Foggy Forest", &is_open);
        if (!render_window) return; 

        day_3_init();
        day_3_input();
        day_3_process_input();

        ImGui::Text("%d", _d3_state->result);

        ImGui::End();
    }
};
