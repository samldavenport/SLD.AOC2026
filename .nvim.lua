local overseer = require("overseer")
local bin_dir = vim.fn.getcwd() .. "/build/debug/bin"

overseer.register_template({
    name = "Build Debug",

    builder = function()
        return {
            cmd = { "pwsh.exe" },
            args = {
                "-NoProfile",
                "-Command",
                "cmake -S . -B build/debug -DCMAKE_BUILD_TYPE=Debug"
                    .. " -DCMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG=" .. bin_dir
                    .. " && cmake --build build/debug --config Debug",
            },
            cwd = vim.fn.getcwd(),
            components = {
                "default",
            },
        }
    end,
})
vim.keymap.set("n", "<C-b>", function()
    require("overseer").run_template({
        name = "Build Debug",
    })
end, {})

overseer.register_template({
    name = "Run Debug",

    builder = function()
        return {
            cmd = { bin_dir .. "/aoc2026.exe" },
            cwd = bin_dir,
            components = {
                "default",
            },
        }
    end,
})
vim.keymap.set("n", "<F5>", function()
    require("overseer").run_template({
        name = "Run Debug",
    })
end, {})

