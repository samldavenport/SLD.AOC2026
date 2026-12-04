#ifndef AOC2026_HPP
#define AOC2026_HPP

#include <Windows.h>
#include <sld.hpp>
#include <sld-opengl.hpp>
#include <sld-strings.hpp>
#include <assert.h>
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_win32.h>

// the dockspace needs the imgui docking branch (vcpkg feature "docking-experimental")
#ifndef IMGUI_HAS_DOCK
#   error "imgui was built without docking support, enable the docking-experimental feature in vcpkg.json"
#endif

using namespace sld;

#define AOC2026_ARENA_SIZE sld::size_kilobytes(64) 

#define AOC2026_FUNC     static
#define AOC2026_INTERNAL static

namespace aoc2026 {
   
    static constexpr u32 INPUT_BUFFER_SIZE = size_kilobytes(32);
    
    //--------------------------------------------------------------------
    // ARENAS 
    //--------------------------------------------------------------------
   
    struct arena;
    struct arena_list;

    AOC2026_FUNC arena_list* arena_list_create  (void);
    AOC2026_FUNC void        arena_list_destroy (void);
    AOC2026_FUNC arena*      arena_alloc        (arena_list* list);
    AOC2026_FUNC void        arena_free         (arena_list* list, arena* a);
    AOC2026_FUNC void        arena_reset        (arena* a);
    AOC2026_FUNC u32         arena_save         (arena* a);
    AOC2026_FUNC void        arena_revert       (arena* a, const u32 save);
    AOC2026_FUNC void*       arena_push         (arena* a, const u32 size);
    
    //--------------------------------------------------------------------
    // WIN32 MEMORY 
    //--------------------------------------------------------------------
   
    AOC2026_FUNC void* win32_memory_alloc (const u32 size);
    AOC2026_FUNC void  win32_memory_free  (void* mem, const u32 size);

    //--------------------------------------------------------------------
    // WIN32 WINDOW 
    //--------------------------------------------------------------------

    struct win32_window;

    AOC2026_FUNC win32_window* win32_window_open            (void);
    AOC2026_FUNC void          win32_window_init_opengl     (win32_window* window);
    AOC2026_FUNC void          win32_window_init_imgui      (win32_window* window);
    AOC2026_FUNC void          win32_window_frame_start     (win32_window* window);
    AOC2026_FUNC void          win32_window_frame_render    (win32_window* window);
    AOC2026_FUNC void          win32_window_process_events  (win32_window* window);
    AOC2026_FUNC bool          win32_window_quit_received   (win32_window* window);
    AOC2026_FUNC void          win32_window_destroy         (win32_window* window);
    AOC2026_FUNC void          win32_window_close           (void);

    //--------------------------------------------------------------------
    // CONTEXT 
    //--------------------------------------------------------------------

    struct aoc2026 {
        u32           stack_size;
        u32           stack_pos;
        arena_list*   ptr_arena_list;    
        win32_window* ptr_window;
    } static * _aoc2026;

    AOC2026_FUNC aoc2026* aoc2026_create_and_init   (const u32 stack_size, byte* stack_mem);
    AOC2026_FUNC void*    aoc2026_stack_alloc       (const u32 size);
    AOC2026_FUNC bool     aoc2026_update_and_render (void);
    AOC2026_FUNC void     aoc2026_shutdown          (void);
    AOC2026_FUNC arena*   aoc2026_arena_alloc       (void);

    //--------------------------------------------------------------------
    // CHALLENGES 
    //--------------------------------------------------------------------

    AOC2026_FUNC void day_1 (bool& is_open);
    AOC2026_FUNC void day_2 (bool& is_open);
    AOC2026_FUNC void day_3 (bool& is_open);
    AOC2026_FUNC void day_4 (bool& is_open);


};

#endif //AOC2026_HPP
