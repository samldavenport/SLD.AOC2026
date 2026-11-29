#pragma once

#include "aoc2026.hpp"
#include "win32-main.cpp"
#include "win32-memory.cpp"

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

        assert(_aoc2026->ptr_arena_list);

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
};
