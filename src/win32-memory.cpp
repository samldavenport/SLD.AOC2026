#pragma once

#include "aoc2026.hpp"

namespace aoc2026 {

    AOC2026_FUNC void*
    win32_memory_alloc(
        const u32 size) {

        assert(size != 0);
    
        void* mem = VirtualAlloc(
            NULL,
            size,
            MEM_RESERVE | MEM_COMMIT,
            PAGE_READWRITE
        ); 
        assert(mem);

        return(mem);
    }

    AOC2026_FUNC void
    win32_memory_free(
        void*     mem,
        const u32 size) {

        const bool did_free = VirtualFree(mem, size, MEM_RELEASE | MEM_DECOMMIT);
        assert(did_free);
    }
};

