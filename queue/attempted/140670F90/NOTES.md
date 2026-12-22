
## 2r-m14k (claude), 2026-12-22 19:08:59Z

# 0x140670F90: only the slot rbx is saved in

One of the four functions around the request constructor 0x1406707C0 (matched): the constructor is inlined with a constant second argument. In candidate.cpp
everything fits once the guard read has the original's registers, except the caller home slot of the first save: rbx goes to the slot of the second
parameter in the original (rsp+10h), to the first slot behind all used parameters in ours. These functions have a /GS cookie; ours then keeps the home slot of every
used parameter. No parameter type, string buffer type or member-function form changed it, and the profile build (tools/pgodiag.py) of this source also takes the
later slot. tools/homeslot.py allows this difference for other functions but is not tried after the guard's layout, and it refuses here because rbx is
also stored to and loaded from the frame.
