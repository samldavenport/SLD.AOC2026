#ifndef AOC2026_HPP
#define AOC2026_HPP

#include <Windows.h>
#include <sld.hpp>
#include <assert.h>

using namespace sld;

#define AOC2026_ARENA_SIZE sld::size_kilobytes(64) 

#define AOC2026_FUNC     static
#define AOC2026_INTERNAL static

namespace aoc2026 {
   
    //--------------------------------------------------------------------
    // ARENAS 
    //--------------------------------------------------------------------
   
    struct arena;
    struct arena_list;

    AOC2026_FUNC arena_list* arena_list_create  (void);
    AOC2026_FUNC void        arena_list_destroy (void);
    AOC2026_FUNC arena*      arena_alloc        (arena_list* list);
    AOC2026_FUNC void        arena_free         (arena_list* list, arena* a);
    AOC2026_FUNC u32         arena_reset        (arena* a);
    AOC2026_FUNC u32         arena_save         (arena* a);
    AOC2026_FUNC void        arena_revert       (arena* a, const u32 save);
    AOC2026_FUNC void*       arena_push         (arena* a, const u32 size);
    
    //--------------------------------------------------------------------
    // WIN32 MEMORY 
    //--------------------------------------------------------------------
   
    AOC2026_FUNC void* win32_memory_alloc (const u32 size);
    AOC2026_FUNC void  win32_memory_free  (void* mem, const u32 size);

    //--------------------------------------------------------------------
    // CONTEXT 
    //--------------------------------------------------------------------

    struct aoc2026 {
        u32         stack_size;
        u32         stack_pos;
        arena_list* ptr_arena_list;    
    } static * _aoc2026;

    AOC2026_FUNC aoc2026* aoc2026_create_and_init (const u32 stack_size, byte* stack_mem);
    AOC2026_FUNC void*    aoc2026_stack_alloc     (const u32 size);
};

#endif //AOC2026_HPP
