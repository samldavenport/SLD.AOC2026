#pragma once

#include "aoc2026.hpp"
#include <imgui.h>
#include <string.h>

namespace aoc2026 {
    
    enum tile_type_e {
        tile_type_e_empty = '.',
        tile_type_e_tree  = '#'
    };

    enum day_3_part_e {
        day_3_part_e_1 = 0,
        day_3_part_e_2 = 1,
    };

    struct day_3_state {
        arena* arena;
        cchar* input;
        u32    save_point;
        u32    result;
        u32    day_3_part;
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
            _d3_state->day_3_part    = day_3_part_e_1;
        };

        assert(_d3_state->arena);
        assert(_d3_state->input);
    }

    inline void
    day_3_input(void) {
        
        const ImGuiInputTextFlags flags = ImGuiInputTextFlags_AllowTabInput;

        const cchar* part_options[] = {
            "Part 1",
            "Part 2"
        };

        const cchar* preview_val   = part_options[_d3_state->day_3_part];
        const char*  items[]       = { "Part 1", "Part 2" };

        if (ImGui::BeginCombo("Part", preview_val, flags))
        {
            for (int n = 0; n < IM_COUNTOF(items); n++)
            {
                const bool is_selected = ( _d3_state->day_3_part == n);
                if (ImGui::Selectable(items[n], is_selected))
                    _d3_state->day_3_part = n;

                // Set the initial focus when opening the combo (scrolling + keyboard navigation focus)
                if (is_selected)
                    ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }       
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
    day_3_part_1(
        const u32 count_rows,
        const u32 count_cols) {

        // go through the rows and columns
        // +1 to account for newline
        const u32 row_width = count_cols + 1; 
        for (
            u32 i_row = 0;
                i_row < count_rows;
              ++i_row) {

            const u32 offset = i_row * row_width;

            for (
                u32 i_col = 0;
                    i_col < count_cols;
                  ++i_col) {

                const u32   i_char  = offset + i_col; 
                const cchar c0      = _d3_state->input[i_char];   
                const bool  is_tree = (c0 == tile_type_e_tree); 
            
                if (is_tree) {

                    // advance until we hit another tree
                    // that distance is the potential square size
                    // it is also possible that one tile can be a
                    // member of multiple squares
                    u32  square_size = 0;
                    for (
                        u32 j_col = i_col+1;
                            j_col < count_cols;
                          ++j_col) {

                        const u32   j_char = offset + j_col;
                        const cchar c1     = _d3_state->input[j_char]; 
                        
                        if (c1 == tile_type_e_tree) {
                            square_size = j_col - i_col; 
                        
                            // otherwise, we need to check if we have
                            // enough rows to check for a square
                            const u32 bottom_row = i_row + square_size;
                            if (bottom_row > count_rows) continue;
                           
                            // now, check the bottom row
                            // if both spots are a tree, we have a square
                            const u32   bottom_row_offset = bottom_row * row_width;
                            const u32   i_c2              = bottom_row_offset + i_col;
                            const u32   i_c3              = i_c2 + square_size;
                            const cchar c2                = _d3_state->input[i_c2];
                            const cchar c3                = _d3_state->input[i_c3];
                        
                            const bool is_square = (
                                c2 == tile_type_e_tree &&
                                c3 == tile_type_e_tree
                            );

                            if (is_square) {
                                ++_d3_state->result;
                            }
                        }
                    }
                }
            }
        }
    }

    inline void 
    day_3_part_2(
        const u32 count_rows,
        const u32 count_cols) {

        // go through the rows and columns
        // +1 to account for newline
        const u32 row_width = count_cols + 1; 
        for (
            u32 i_row = 0;
                i_row < count_rows;
              ++i_row) {

            const u32 offset = i_row * row_width;

            for (
                u32 i_col = 0;
                    i_col < count_cols;
                  ++i_col) {

                const u32   i_char  = offset + i_col; 
                const cchar c0      = _d3_state->input[i_char];   
                const bool  is_tree = (c0 == tile_type_e_tree); 
            
                if (is_tree) {

                    // advance until we hit another tree
                    // that distance is the potential square size
                    // it is also possible that one tile can be a
                    // member of multiple squares
                    u32  square_size = 0;
                    for (
                        u32 j_col = i_col+1;
                            j_col < count_cols;
                          ++j_col) {

                        const u32   j_char = offset + j_col;
                        const cchar c1     = _d3_state->input[j_char]; 
                        
                        if (c1 == tile_type_e_tree) {
                            square_size = j_col - i_col; 
                        
                            // otherwise, we need to check if we have
                            // enough rows to check for a square
                            const u32 bottom_row = i_row + square_size;
                            if (bottom_row > count_rows) continue;
                           
                            // now, check the bottom row
                            // if both spots are a tree, we have a square
                            const u32   bottom_row_offset = bottom_row * row_width;
                            const u32   i_c2              = bottom_row_offset + i_col;
                            const u32   i_c3              = i_c2 + square_size;
                            const cchar c2                = _d3_state->input[i_c2];
                            const cchar c3                = _d3_state->input[i_c3];
                        
                            const bool is_square = (
                                c2 == tile_type_e_tree &&
                                c3 == tile_type_e_tree
                            );

                            if (is_square) {
                                ++_d3_state->result;
                            }
                        }
                    }

                    // now, we need to check for rotated squares
                    // the tiles are similar to how a knight moves in chess
                    // there will never be another corner in the same row,
                    // so start in the next row
                    for (
                        u32 j_row = i_row + 1;
                            j_row < count_rows;
                          ++j_row) {

                        const u32 j_row_offset = row_width * j_row;

                        for (
                            u32 j_col = 0;
                                j_col < count_cols;
                              ++j_col) {

                            // get the next character
                            // if its not a tree continue
                            const s32  i_c1 = j_row_offset + j_col;
                            const char c1   = _d3_state->input[i_c1]; 
                            if (c1 != tile_type_e_tree) continue;
                           
                            // we have a tree, now we need the down/over diff
                            // from c0
                            const s32 c0_c1_diff_x = j_col - i_col;
                            const s32 c0_c1_diff_y = i_row - j_row;
                        
                            // invert the diffs to get the location of c2 
                            // check that it is valid
                            const s32   c0_c2_diff_x =  c0_c1_diff_y;
                            const s32   c0_c2_diff_y = -c0_c1_diff_x;
                            const u32   c2_row       = (u32)(i_row - c0_c2_diff_y);
                            const u32   c2_col       = (u32)(i_col + c0_c2_diff_x); 
                            if (
                                c2_row > count_rows ||
                                c2_col > count_cols ||
                                c0_c2_diff_x == 0   ||
                                c0_c2_diff_y == 0)
                            continue;

                            // check if c2 is a tree
                            const u32   i_c2 = (c2_row * row_width) + c2_col;  
                            const cchar c2   = _d3_state->input[i_c2]; 
                            if (c2 != tile_type_e_tree) continue;

                            // now, the diffs between c0 and c1 should be the same
                            // as c2 and c3
                            const s32   c2_c3_diff_x = c0_c1_diff_x;
                            const s32   c2_c3_diff_y = c0_c1_diff_y;
                            const u32   c3_row       = (u32)(c2_row - c2_c3_diff_y); 
                            const u32   c3_col       = (u32)(c2_col + c2_c3_diff_x); 
                            if (
                                c3_row > count_rows ||
                                c3_col > count_cols ||
                                c2_c3_diff_x == 0   ||
                                c2_c3_diff_y == 0)
                            continue;
                            
                            // check if c3 is a tree
                            const u32   i_c3         = (c3_row * row_width) + c3_col; 
                            const cchar c3           = _d3_state->input[i_c3]; 
                            if (c3 != tile_type_e_tree) continue;
                       
                            // this is a rotated square, update the count
                            ++_d3_state->result; 
                        }
                    }
                }
            }
        }
    }

    inline void
    day_3_process_input(void) {

        if (!_d3_state->process_input) return;

        arena_revert(_d3_state->arena, _d3_state->save_point);
        
        _d3_state->process_input = false;
        _d3_state->result        = 0;

        // first, we need to count rows and columns 
        u32 count_rows = 1;
        u32 count_cols = 0;
        for (
            u32 i_char = 0;
            i_char < INPUT_BUFFER_SIZE;
            ++i_char
        ) {
            const cchar c = _d3_state->input[i_char];
            if (c == '\n') ++count_rows;
            if (c == '\0') break;
        }
        for (
            u32 i_char = 0;
            i_char < INPUT_BUFFER_SIZE;
            ++i_char
        ) {
            const cchar c = _d3_state->input[i_char];
            if (c == '\n') break;
           ++count_cols;
        }
      
        // it should always be a square
        if (count_cols != count_rows) return;

        switch (_d3_state->day_3_part) {
            case (day_3_part_e_1): day_3_part_1(count_rows, count_cols); break;
            case (day_3_part_e_2): day_3_part_2(count_rows, count_cols); break;
            default:               day_3_part_1(count_rows, count_cols); break;
        }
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
