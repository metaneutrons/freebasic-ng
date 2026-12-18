'' Query desktop info before opening the window, then check driver selection.
dim as integer w, h, depth, refresh
screeninfo w, h, depth, refresh
if w <= 0 or h <= 0 then end 1

screenres 160, 120, 32
if err <> 0 then end 2
dim as string driver
screeninfo , , , , , , driver
line (0, 0)-(159, 119), rgb(30, 60, 90), bf
sleep 100
screen 0
print driver
