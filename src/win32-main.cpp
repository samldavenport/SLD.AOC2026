#include "aoc2026.hpp" 
#include "sld.hpp"
#include <stack>

static const u32 stack_size = sld::size_kilobytes(64);
static byte      stack_mem[stack_size];

int WINAPI
wWinMain(
    HINSTANCE h_instance,
    HINSTANCE h_prev_instance,
    PWSTR     cmd_line,
    int       cmd_show) {

    auto ctx = aoc2026::aoc2026_create_and_init(stack_size, stack_mem);
    assert(ctx);

    // one frame per call, returns false once the window has quit
    while (aoc2026::aoc2026_update_and_render());

    aoc2026::aoc2026_shutdown();

    return(0);
}
