extern "C"
    declare function fb_ProfileSetFileName(byval path as const zstring ptr) as long
end extern
fb_InitProfileCycles()
fb_ProfileSetFileName("cycle-probe.txt")
if fb_EndProfileCycles(0) <> 0 then end 1
dim as integer h = freefile
if open("cycle-probe.txt" for input as #h) <> 0 then end 2
dim as string header
line input #h, header
close #h
kill "cycle-probe.txt"
if instr(header, "Cycle Count Profiling results") = 0 then end 3
