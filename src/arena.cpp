#pragma once

#include "aoc2026.hpp"

namespace aoc2026 {

    //--------------------------------------------------------------------
    // METHOD DECLARATIONS 
    //--------------------------------------------------------------------
   

    //--------------------------------------------------------------------
    // DEFINITIONS 
    //--------------------------------------------------------------------
    
    struct arena {
        arena* next;
        arena* prev;
        u32    pos;
    };

    struct arena_list {
        arena* first;
        arena* last;
    };
    
    //--------------------------------------------------------------------
    // ARENA FUNCTIONS 
    //--------------------------------------------------------------------
    
    AOC2026_FUNC arena_list*
    arena_list_create(
        void) {

        auto list = (arena_list*)aoc2026_stack_alloc(sizeof(arena_list));
        assert(list);

        list->first = NULL;
        list->last  = NULL;

        _aoc2026->ptr_arena_list = list;
    
        return(list);
    }

    AOC2026_FUNC void
    arena_list_destroy(
        void) {

        assert(_aoc2026);
        auto list = _aoc2026->ptr_arena_list;
        assert(list);

        for (
            arena* a = list->first;
            a != NULL;
            a = a->next) {

            win32_memory_free((void*)a, AOC2026_ARENA_SIZE);
        }
    
        list->first = NULL;
        list->last  = NULL;
    }
    
    AOC2026_FUNC arena*
    arena_alloc(
        void) {

        auto list = _aoc2026->ptr_arena_list;
        assert(list);

        auto a = (arena*)win32_memory_alloc(AOC2026_ARENA_SIZE); 
        assert(a); 
       
        a->pos  = (sizeof(arena));
        a->prev = NULL;

        if (list->first == NULL) {
            assert(list->last == NULL);

            a->next = NULL;
            list->first = a;
            list->last  = a;
            return(a);
        }

        assert(list->last != NULL);

        auto next = list->first;
        if (next) {
            next->prev = a;
            a->next = next;
            list->first = a;
        }

        return(a);
    }

    AOC2026_FUNC void
    arena_free(
        arena* a) {

        assert(a);

        auto list = _aoc2026->ptr_arena_list;
        assert(list);
        
        const bool is_first = (a == list->first);
        const bool is_last  = (a == list->last);
        auto       prev     = a->prev;
        auto       next     = a->next;

        if (prev)     prev->next  = next;
        if (next)     next->prev  = prev;
        if (is_first) list->first = next;
        if (is_last)  list->last  = prev;

        win32_memory_free((void*)a, AOC2026_ARENA_SIZE);
    }

    AOC2026_FUNC u32
    arena_reset(
        arena* a) {

        assert(a);
        a->pos = sizeof(arena);

    }
    
    AOC2026_FUNC u32
    arena_save(
        arena* a) {

        assert(a);
        return(a->pos);
    }

    AOC2026_FUNC void
    arena_revert(
        arena* a,
        const u32 save) {

        assert(a);
        assert(save >  sizeof(arena));
        assert(save <= a->pos);

        a->pos = save;
    }

    AOC2026_FUNC void*
    arena_push(
        arena*    a,
        const u32 size) {

        assert(a);
        assert(a->pos >  sizeof(arena));
        assert(a->pos <  AOC2026_ARENA_SIZE);
        assert(size   != 0);
    
        const u32 new_pos = a->pos + size;
        if (new_pos > AOC2026_ARENA_SIZE) {
            return(NULL);
        }
    
        void* mem = (void*)((addr)a + a->pos);
        a->pos = new_pos;
        return(mem);
    }
};
