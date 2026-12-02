#pragma once

#include "aoc2026.hpp"
#include "sld.hpp"
#include <cerrno>
#include <imgui.h>
#include <string.h>

namespace aoc2026 {

    static constexpr u32 DAY_1_INPUT_BUFFER_SIZE = size_kilobytes(16);

    struct day_1_state {
        arena* arena;
        cchar* input;
        bool   process_input;
        u32    save_point;
        u32    number_capacity;
        u32    number_count;
        u32*   array_numbers;
        u32*   array_occurrences;
        u32    result;
    } static * _d1_state;

    inline void
    day_1_init(void) {

        if (!_d1_state) {
            _d1_state = (day_1_state*)aoc2026_stack_alloc(sizeof(day_1_state));
            assert(_d1_state);

            _d1_state->arena         = aoc2026_arena_alloc();
            _d1_state->input         = (cchar*)arena_push(_d1_state->arena,  DAY_1_INPUT_BUFFER_SIZE);
            _d1_state->process_input = false;
            _d1_state->save_point    = arena_save(_d1_state->arena);
        };

        assert(_d1_state->arena);
        assert(_d1_state->input);
    }

    inline void
    day_1_input(void) {
        
        const ImGuiInputTextFlags flags = ImGuiInputTextFlags_AllowTabInput;

        ImGui::InputTextMultiline(
            "##day_1_input",
            _d1_state->input,
            DAY_1_INPUT_BUFFER_SIZE,
            ImVec2(-FLT_MIN, ImGui::GetTextLineHeight() * 16),
            flags
        );

        if (ImGui::Button("Submit")) {
            _d1_state->process_input = true;
        }
        
    }

    inline void
    day_1_process_input(void) {

        if (!_d1_state->process_input) return;
        _d1_state->process_input = false;


        arena_revert(_d1_state->arena, _d1_state->save_point);

        // count lines, there is always at least one
        u32 count_lines = 1;
        for (
            u32 i_char = 0;
                i_char < DAY_1_INPUT_BUFFER_SIZE;
              ++i_char) {

            const cchar c = _d1_state->input[i_char];
            if (c == '\0') break;
            if (c == '\n') ++count_lines;
        }

        if (count_lines == 0) return;

        // the number of lines is our capacity
        _d1_state->number_capacity   = count_lines;
        _d1_state->number_count      = 0;
        _d1_state->array_numbers     = (u32*)arena_push(_d1_state->arena, sizeof(u32) * count_lines);
        _d1_state->array_occurrences = (u32*)arena_push(_d1_state->arena, sizeof(u32) * count_lines);

        //parse numbers line by line
        u32 i_line = 0;
        for (
            cchar* line_cstr = strtok(_d1_state->input, "\n");
                   line_cstr != NULL && i_line < count_lines;
                   line_cstr = strtok(NULL, "\n")
        ) {
            
            ++i_line;

            // parse the number
            errno                   = 0;
            cchar*    line_end_cstr = NULL;
            const u32 number        = (u32)strtol(line_cstr, &line_end_cstr, 10);

            // check the number is valid
            const bool is_valid = (
                line_cstr      != line_end_cstr &&
                *line_end_cstr == '\0'          &&
                errno          == 0
            );
            if (!is_valid) continue;

            // we have a number, so check for occurences
            bool found_reoccurence = false;
            for (
                u32 i_number = 0;
                    i_number < _d1_state->number_count;
                  ++i_number
            ) {
                if (_d1_state->array_numbers[i_number] == number) {
                    ++_d1_state->array_occurrences[i_number];
                    found_reoccurence = true;
                }
            }

            // if we found a reoccurence, go to the next number
            if (found_reoccurence) continue;

            // otherwise, add the number to the list
            // and update the count
            u32& i_number = _d1_state->number_count; 
            _d1_state->array_numbers     [i_number] = number;
            _d1_state->array_occurrences [i_number] = 1;
            ++i_number;
        }

        // if we don't have at least 3 numbers, the list is invalid
        if (_d1_state->number_count < 3) return;

        // now we can sort the numbers
        const u32 max_outer_passes      = _d1_state->number_count - 1;
        const u32 max_inner_comparisons =  (_d1_state->number_count * (_d1_state->number_count - 1)) / 2;
        for (
            u32 i_pass = 0;
                i_pass < max_outer_passes;
              ++i_pass
        ) {
          
            bool did_swap = false;

            for (
                u32 i_occurrence = 0;
                    i_occurrence < _d1_state->number_count - i_pass - 1;
                  ++i_occurrence
            ) {

                const u32 occurrence_curr = _d1_state->array_occurrences[i_occurrence];
                const u32 occurrence_next = _d1_state->array_occurrences[i_occurrence + 1];

                if (occurrence_curr > occurrence_next) {
                    const u32 number_curr = _d1_state->array_numbers[i_occurrence];
                    const u32 number_next = _d1_state->array_numbers[i_occurrence + 1];
                    _d1_state->array_occurrences [i_occurrence + 1] = occurrence_curr;
                    _d1_state->array_occurrences [i_occurrence]     = occurrence_next;
                    _d1_state->array_numbers     [i_occurrence + 1] = number_curr;
                    _d1_state->array_numbers     [i_occurrence]     = number_next;
                    did_swap = true; 
                }
            }

            if (!did_swap) break;
        }
    
        // now, grab the top 3 numbers and multiply together
        const u32 i_number_top = _d1_state->number_count - 1;
        const u32 number_0     = _d1_state->array_numbers[i_number_top];
        const u32 number_1     = _d1_state->array_numbers[i_number_top - 1];
        const u32 number_2     = _d1_state->array_numbers[i_number_top - 2];
        _d1_state->result      =  number_0 * number_1 * number_2;
    }


    AOC2026_FUNC void
    day_1(
        bool& is_open) {

        const bool render_window = is_open && ImGui::Begin("Day 1: Dusty Shed", &is_open);
        if (!render_window) return; 

        day_1_init();
        day_1_input();
        day_1_process_input();

        ImGui::Text("%d", _d1_state->result);

        ImGui::End();
    }
};
