#include "fbgfx.bi"
using fb
for iteration as integer = 1 to 5
    screenres 160, 120, 32, , GFX_FULLSCREEN
    if err <> 0 then end 1
    dim as string driver
    screeninfo , , , , , , driver
    if driver <> "Wayland" then end 2
    line (0,0)-(159,119), rgb(55, 66, 77), bf
    sleep 80, 1
    screen 0
next
print "Weston fullscreen lifecycle passed"
