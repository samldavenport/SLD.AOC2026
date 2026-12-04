#pragma once

#include "aoc2026.hpp"
#include "win32-main.cpp"
#include "win32-memory.cpp"
#include "win32-window.cpp"
#include "arena.cpp"
#include "day-1.cpp"
#include "day-2.cpp"
#include "day-3.cpp"
#include "day-4.cpp"
#include <imgui.h>

namespace aoc2026 {

    AOC2026_FUNC aoc2026*
    aoc2026_create_and_init(
        const u32 stack_size,
        byte*     stack_mem) {

        assert(stack_size >  sizeof(aoc2026));
        assert(stack_mem  != NULL);

        _aoc2026 = (aoc2026*)stack_mem;
        _aoc2026->stack_pos      = sizeof(aoc2026);
        _aoc2026->stack_size     = stack_size;
        _aoc2026->ptr_arena_list = arena_list_create();        
        _aoc2026->ptr_window     = win32_window_open();

        assert(_aoc2026->ptr_arena_list);
        assert(_aoc2026->ptr_window);

        return(_aoc2026);
    }

    AOC2026_FUNC void*
    aoc2026_stack_alloc(
        const u32 size) {

        assert(size != 0);
        assert(_aoc2026);

        const u32 new_pos = size + _aoc2026->stack_pos;
        if (new_pos > _aoc2026->stack_size) {
            return(NULL);
        }

        const addr start = (addr)_aoc2026;
        void*      mem   = (void*)(start + _aoc2026->stack_pos); 
    
        _aoc2026->stack_pos = new_pos;

        return(mem);
    }
    
    AOC2026_FUNC bool
    aoc2026_update_and_render(
        void) {

        assert(_aoc2026);
        win32_window* window = _aoc2026->ptr_window;
        assert(window);

        // pump the queue first, WM_QUIT sets the quit flag
        win32_window_process_events(window);
        if (win32_window_quit_received(window)) {
            return(false);
        }

        static bool show_demo_window = false;
        static bool show_day_1       = false;
        static bool show_day_2       = false;
        static bool show_day_3       = false;
        static bool show_day_4       = false;

        // frame
        win32_window_frame_start  (window);

        if (ImGui::BeginMainMenuBar()) {

            if (ImGui::BeginMenu("Challenges")) {

                ImGui::MenuItem("Day 1: Dusty Shed",           NULL, &show_day_1);
                ImGui::MenuItem("Day 2: Fulminating Farmland", NULL, &show_day_2);
                ImGui::MenuItem("Day 3: Foggy Forest",         NULL, &show_day_3);
                ImGui::MenuItem("Day 4: Perilous Pier",        NULL, &show_day_4);
                ImGui::EndMenu();
            }

            if (ImGui::BeginMenu("ImGui")) {

                ImGui::MenuItem("Demo", NULL, &show_demo_window);
                ImGui::EndMenu();
            } 
            

            ImGui::EndMainMenuBar();
        }

        if (show_demo_window) {
            ImGui::ShowDemoWindow(&show_demo_window);
        }

        day_1(show_day_1);
        day_2(show_day_2);
        day_3(show_day_3);
        day_4(show_day_4);

        win32_window_frame_render (window);

        return(true);
    }

    AOC2026_FUNC void
    aoc2026_shutdown(
        void) {

        assert(_aoc2026);

        // imgui, opengl, then the window itself
        if (_aoc2026->ptr_window) {
            win32_window_destroy(_aoc2026->ptr_window);
            _aoc2026->ptr_window = NULL;
        }

        // free every arena; the list header itself lives on the stack, so it stays
        if (_aoc2026->ptr_arena_list) {
            arena_list_destroy();
            _aoc2026->ptr_arena_list = NULL;
        }
    }
    
    AOC2026_FUNC arena*
    aoc2026_arena_alloc(
        void) {

        assert(_aoc2026);

        arena* a = arena_alloc(_aoc2026->ptr_arena_list);
        return(a);
    }
};
