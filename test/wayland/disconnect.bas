#include "fbgfx.bi"
using fb
screenres 160, 120, 32
if err <> 0 then end 1
line (0,0)-(159,119), rgb(&hC8,&h20,0), bf
dim as double deadline = timer + 5
dim as EVENT e
do while timer < deadline
    while screenevent(@e)
        if e.type = EVENT_WINDOW_CLOSE then
            screen 0
            print "Wayland compositor disconnect passed"
            end 0
        end if
    wend
    sleep 10, 1
loop
screen 0
end 2
