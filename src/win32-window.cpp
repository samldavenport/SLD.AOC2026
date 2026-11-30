#pragma once

#include "aoc2026.hpp"
#include "font-opensans.hpp"

// ImGuiWindow, ImGuiDockNode, DockBuilderGetNode and FocusWindow live in the internal header
#include <imgui_internal.h>

// imgui_impl_win32.h leaves this declaration under #if 0, so we declare it ourselves
extern IMGUI_IMPL_API LRESULT
ImGui_ImplWin32_WndProcHandler(
    HWND   handle,
    UINT   message,
    WPARAM w_param,
    LPARAM l_param);

namespace aoc2026 {

    struct win32_window {
        HWND       handle;
        HDC        device_context;
        WNDCLASSA  class_type;
        gl_context gl;
        bool       quit_received;
    };

    AOC2026_FUNC LRESULT CALLBACK
    win32_window_callback(
        HWND   handle,
        UINT   message,
        WPARAM w_param,
        LPARAM l_param) {

        LRESULT result = ImGui_ImplWin32_WndProcHandler(
            handle,
            message,
            w_param,
            l_param
        );
        if (result) {
            return(result);
        }

        switch(message) {

            // don't destroy the window here, imgui and opengl still need it to shut down
            // quit the loop instead, win32_window_destroy tears everything down in order
            case(WM_CLOSE): {
                PostQuitMessage(0);
                return(0);
            } break;

            case(WM_DESTROY): {
                PostQuitMessage(0);
                return(0);
            } break;

            default: break;
        }

        result = DefWindowProcA(
            handle,
            message,
            w_param,
            l_param
        );

        return(result);
    }

    AOC2026_FUNC win32_window*
    win32_window_open(
        void) {

        auto window = (win32_window*)aoc2026_stack_alloc(sizeof(win32_window));
        assert(window);
        if (!window) {
            return(NULL);
        }

        // stack memory is not guaranteed to be zeroed
        *window = {};

        // register the window class
        window->class_type.lpfnWndProc   = win32_window_callback;
        window->class_type.hInstance     = GetModuleHandleA(NULL);
        window->class_type.lpszClassName = "AOC2026 Window";
        window->class_type.style         = CS_OWNDC | CS_HREDRAW | CS_VREDRAW;
        window->class_type.hCursor       = LoadCursorA(NULL, (LPCSTR)IDC_ARROW);

        const ATOM class_atom = RegisterClassA(&window->class_type);
        assert(class_atom);

        // center the window on the work area (the screen minus the taskbar) of the monitor the mouse is on
        const s32 window_width  = 1024;
        const s32 window_height = 768;

        // fall back to the primary monitor if the cursor position can't be read
        POINT cursor_pos = {0, 0};
        (void)GetCursorPos(&cursor_pos);

        MONITORINFO monitor_info = {};
        monitor_info.cbSize = sizeof(monitor_info);
        const HMONITOR monitor = MonitorFromPoint(cursor_pos, MONITOR_DEFAULTTOPRIMARY);
        const bool     has_info = GetMonitorInfoA(monitor, &monitor_info);
        assert(has_info);

        const RECT work_area   = monitor_info.rcWork;
        const s32  work_width  = (work_area.right  - work_area.left);
        const s32  work_height = (work_area.bottom - work_area.top);

        // if the window is bigger than the work area, pin it to the top left instead of going off screen
        s32 window_x = work_area.left + ((work_width  - window_width)  / 2);
        s32 window_y = work_area.top  + ((work_height - window_height) / 2);
        if (window_x < work_area.left) window_x = work_area.left;
        if (window_y < work_area.top)  window_y = work_area.top;

        // create window handle
        window->handle = CreateWindowA(
            window->class_type.lpszClassName,
            "AOC 2026",
            WS_OVERLAPPEDWINDOW,
            window_x,
            window_y,
            window_width,
            window_height,
            NULL,
            NULL,
            window->class_type.hInstance,
            NULL
        );
        assert(window->handle);

        // create device context
        window->device_context = GetDC(window->handle);
        assert(window->device_context);

        // graphics + ui (opengl must be up before the imgui opengl backend)
        win32_window_init_opengl (window);
        win32_window_init_imgui  (window);

        // show window
        (void)ShowWindow(window->handle, SW_SHOW);

        return(window);
    }

    AOC2026_FUNC void
    win32_window_init_opengl(
        win32_window* window) {

        assert(window);
        gl_context*    ctx         = &window->gl;
        color_rgba_u32 clear_color = 0x212121FF;

        // the viewport is the client area, not the whole window (which includes the border and title bar)
        RECT client_rect;
        GetClientRect(window->handle, &client_rect);

        const u32 viewport_width  = (client_rect.right  - client_rect.left);
        const u32 viewport_height = (client_rect.bottom - client_rect.top);

        gl_context_init_win32             (ctx, window->handle);
        gl_context_enable_depth_buffering (ctx);
        gl_context_enable_smoothing       (ctx);
        gl_context_set_clear_color_rgba   (ctx, clear_color);
        gl_context_update_viewport        (ctx, 0,0, viewport_width, viewport_height);

        // vsync, so SwapBuffers waits for the display instead of the loop running flat out
        // the driver can override it, the engine also caps the frame rate in case it does
        if (WGLEW_EXT_swap_control) {
            (void)wglSwapIntervalEXT(1);
        }
    }

    AOC2026_FUNC void
    win32_window_init_imgui(
        win32_window* window) {

        assert(window);

        // initialize context
        IMGUI_CHECKVERSION();
        ImGuiContext* imgui_context = ImGui::CreateContext();
        assert(imgui_context);

        // initialize win32/opengl methods
        bool did_init_impl = true;
        did_init_impl &= ImGui_ImplWin32_InitForOpenGL (window->handle);
        did_init_impl &= ImGui_ImplOpenGL3_Init        ("#version 330");
        assert(did_init_impl);

        // enable docking
        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

        // load custom font
        ImFontConfig config;
        config.FontDataOwnedByAtlas = false;

        ImFont* opensans_regular = io.Fonts->AddFontFromMemoryTTF(
            (void*)OPENSANS_REGULAR_DATA,
            OPENSANS_REGULAR_SIZE,
            18.0f,
            &config
        );
        assert(opensans_regular);
    }
    
    AOC2026_FUNC void
    win32_window_frame_start(
        win32_window* window) {

        gl_context_clear_viewport(&window->gl);
        
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        // full-window dockspace, central node passes through to the game view
        const ImGuiID dockspace_id = ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);

        // the dockspace's host window takes the focus when it first appears,
        // and while any gui window has the focus the game doesn't get the keyboard
        // it's only there to hold the docked windows, so it never keeps the focus
        const ImGuiWindow*   focused   = ImGui::GetCurrentContext()->NavWindow;
        const ImGuiDockNode* dockspace = ImGui::DockBuilderGetNode(dockspace_id);
        // the node's host is a child window, the one that takes the focus is its root
        const bool is_host_focused = (
            focused                 != NULL &&
            dockspace               != NULL &&
            dockspace->HostWindow   != NULL &&
            dockspace->HostWindow->RootWindow == focused
        );
        if (is_host_focused) {
            ImGui::FocusWindow(NULL);
        }   
    }
     
    AOC2026_FUNC void
    win32_window_frame_render(
        win32_window* window) {

        // render imgui
        ImGui::Render();
        ImDrawData* imgui_draw_data = ImGui::GetDrawData();
        assert(imgui_draw_data);

        // draw graphics and swap buffers
        ImGui_ImplOpenGL3_RenderDrawData(imgui_draw_data);
        SwapBuffers(window->device_context);
    }

    AOC2026_FUNC void
    win32_window_process_events(
        win32_window* window) {

        MSG  msg;
        const UINT msg_filter_min = 0;
        const UINT msg_filter_max = 0;
        const UINT msg_remove     = PM_REMOVE;

        assert(window);

        // the window class is registered with the A api, so pump with the A api too
        // (UNICODE is defined, so the unsuffixed macros would resolve to the W versions)
        while (PeekMessageA(&msg, NULL, msg_filter_min, msg_filter_max, msg_remove)) {

            // WM_CLOSE / WM_DESTROY are sent straight to the window procedure, never posted,
            // so the only quit signal that comes through the queue is WM_QUIT from PostQuitMessage
            if (msg.message == WM_QUIT) {
                window->quit_received = true;
                continue;
            }

            // handle the message
            (void)TranslateMessage (&msg);
            (void)DispatchMessageA (&msg);
        }
    }

    AOC2026_FUNC void
    win32_window_destroy(
        win32_window* window) {

        assert(window);

        // imgui first, the opengl backend deletes its gl objects so the context must still be current
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();

        // opengl, sld-opengl has no destroy so release the wgl context directly
        (void)wglMakeCurrent(NULL, NULL);
        if (window->gl.platform_handle) {
            const bool is_deleted = wglDeleteContext(window->gl.platform_handle);
            assert(is_deleted);
            window->gl.platform_handle = NULL;
        }

        // window
        if (window->device_context) {
            (void)ReleaseDC(window->handle, window->device_context);
            window->device_context = NULL;
        }
        if (window->handle) {
            (void)DestroyWindow(window->handle);
            window->handle = NULL;
        }
        (void)UnregisterClassA(window->class_type.lpszClassName, window->class_type.hInstance);
    }

    AOC2026_FUNC bool
    win32_window_quit_received(
        win32_window* window) {

        assert(window);
        return(window->quit_received);
    }

    AOC2026_FUNC void
    win32_window_close(
        void) {

        PostQuitMessage(0);
    }
};
