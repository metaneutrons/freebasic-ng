#include "fbgfx.bi"
using fb
declare function count_entries cdecl alias "count_entries" (byval path as const zstring ptr) as long

sub require(byval condition as integer, byref message as string)
    if condition = 0 then
        screen 0
        print "FAIL: "; message
        end 1
    end if
end sub

dim as integer desktop_w, desktop_h, desktop_depth, desktop_refresh
screeninfo desktop_w, desktop_h, desktop_depth, , , desktop_refresh
require(desktop_w = 800 and desktop_h = 600 and desktop_depth = 32 and desktop_refresh = 60, "desktop output")
dim as long fd_count = count_entries("/proc/self/fd"), thread_count = count_entries("/proc/self/task")
require(fd_count > 0 and thread_count > 0, "resource baseline")
for iteration as integer = 1 to 5
    dim as integer expected_w = 160, expected_h = 120, scale = 1
    dim as integer colors(0 to 3)
    if iteration = 2 or iteration = 4 then
        screenres 160, 120, iif(iteration = 2, 8, 16)
    elseif iteration = 3 then
        screen 8
        expected_w = 640: expected_h = 200: scale = 2
    else
        screenres 160, 120, 32
    end if
    require(err = 0, "open screen")
    if iteration = 2 or iteration = 3 then
        palette 1, &hC8, &h20, 0
        palette 2, 0, &hC8, &h20
        palette 3, &h20, &h30, &hC8
        palette 4, &hC8, &h20, &hC8
        for i as integer = 0 to 3: colors(i) = i + 1: next
    else
        colors(0) = rgb(&hC8,&h20,0)
        colors(1) = rgb(0,&hC8,&h20)
        colors(2) = rgb(&h20,&h30,&hC8)
        colors(3) = rgb(&hC8,&h20,&hC8)
    end if
    dim as string driver
    dim as integer screen_w, screen_h
    screeninfo screen_w, screen_h, , , , , driver
    require(driver = "Wayland" and screen_w = expected_w and screen_h = expected_h, "native software screen")
    dim as integer x, y, z, buttons, clip
    require(getmouse(x,y,z,buttons,clip) <> 0, "initial mouse state")
    require(multikey(SC_A) = 0, "initial key state")
    screencontrol SET_WINDOW_TITLE, "Wayland qualification"
    screensync
    line (0,0)-(expected_w-1,expected_h-1), colors(0), bf
    dim as EVENT e
    dim as integer seen = 0, phase = 0
    dim as double deadline = timer + 8
    do while timer < deadline and phase < 4
        do while screenevent(@e)
            select case e.type
            case EVENT_WINDOW_GOT_FOCUS: seen or= 1
            case EVENT_MOUSE_ENTER: seen or= 2
            case EVENT_MOUSE_MOVE
                require(e.x = 25 and e.y = 35 \ scale and e.dx = 17 and e.dy = (35 \ scale) - (10 \ scale), "pointer coordinates and delta")
                seen or= 4
            case EVENT_KEY_PRESS
                if e.scancode = SC_A then
                    require(e.ascii = iif(phase = 0, asc("A"), asc("a")), "key character")
                    seen or= 8
                end if
                if e.scancode = SC_ENTER and phase = 2 then seen or= 16384
            case EVENT_MOUSE_BUTTON_PRESS
                if e.button = BUTTON_LEFT then seen or= 16
                if e.button = BUTTON_RIGHT then seen or= 1024
            case EVENT_MOUSE_WHEEL
                require(e.z = 1, "fractional wheel movement")
                seen or= 32
            case EVENT_MOUSE_HWHEEL
                require(e.w = 1, "horizontal wheel movement")
                seen or= 64
            case EVENT_KEY_RELEASE
                if e.scancode = SC_A then seen or= 128
            case EVENT_MOUSE_BUTTON_RELEASE
                if e.button = BUTTON_LEFT then seen or= 256
            case EVENT_MOUSE_DOUBLE_CLICK
                require(e.button = BUTTON_LEFT, "double click button")
                seen or= 512
            case EVENT_WINDOW_LOST_FOCUS: seen or= 2048
            case EVENT_MOUSE_EXIT: seen or= 4096
            case EVENT_WINDOW_CLOSE: seen or= 8192
            end select
        loop
        if phase = 0 and (seen and 127) = 127 then
            require(multikey(SC_A), "held key")
            require(getkey = asc("A"), "queued shifted key")
            require(getmouse(x,y,z,buttons,clip) = 0, "getmouse")
            require(x = 25 and y = 35 \ scale and z = 1 and buttons = BUTTON_LEFT and clip = 0, "mouse state")
            setmouse 77, 88, 0, 1
            require(getmouse(x,y,z,buttons,clip) = 0 and x = 25 and y = 35 \ scale and clip = 0, "unsupported warp/confinement")
            setmouse , , 1
            line (0,0)-(expected_w-1,9), colors(1), bf
            phase = 1
        elseif phase = 1 and (seen and 1920) = 1920 then
            require(multikey(SC_A) = 0, "released key")
            require(getmouse(x,y,z,buttons,clip) = 0 and buttons = 0, "released buttons")
            line (0,0)-(expected_w-1,9), colors(2), bf
            phase = 2
        elseif phase = 2 and (seen and 16384) <> 0 then
            line (0,0)-(expected_w-1,9), colors(3), bf
            phase = 3
        elseif phase = 3 and (seen and 14336) = 14336 then
            require(multikey(SC_A) = 0, "focus loss clears held keys")
            require(getmouse(x,y,z,buttons,clip) <> 0, "pointer leave")
            screeninfo screen_w, screen_h
            require(screen_w = expected_w and screen_h = expected_h, "logical size after fullscreen configure")
            require(getkey = asc("a"), "last key before close")
            require(getkey = &h6BFF, "close key")
            phase = 4
        end if
        sleep 10, 1
    loop
    if phase <> 4 then
        screen 0
        print "phase="; phase; " events="; seen
    end if
    require(phase = 4, "complete event sequence")
    screen 0
    require(count_entries("/proc/self/fd") = fd_count, "file descriptor cleanup")
    require(count_entries("/proc/self/task") = thread_count, "thread cleanup")
next
print "Wayland framebuffer, input and lifecycle passed"
