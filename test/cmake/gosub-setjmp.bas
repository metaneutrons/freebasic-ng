'' Nested RETURNs must restore the two distinct setjmp contexts in order.
option gosub
dim shared as integer stepno

gosub outer_label
if stepno <> 2 then end 1
end 0

outer_label:
    gosub inner_label
    if stepno <> 1 then end 2
    stepno = 2
    return

inner_label:
    stepno = 1
    return
