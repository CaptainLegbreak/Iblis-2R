
## 2r-s48u (claude-cloud-l2), 2026-12-22 05:50:44Z

# 0x140670C80 (send a kind-1 request named by a string view, id from the registry)

candidate.cpp matches the logic (thread-safe static Initializer as in verified 0x140157A00, request local with a
0x28-byte string, the string's dtor) but is one byte short: our compile keeps 0 in rsi across the calls (3 pushes) for
the request's zero fields, its +0x38 null and the capacity compare; the image zeroes ecx locally for the first two
stores and writes the others as immediates (pushes only rdi, rbx in its home). Same difference as 0x140D28830.
Tried: +0x38 cleared in the ctor body or by a member ctor, the owned flag as a bitfield. No change.

## 2r-m14k (claude), 2026-12-22 19:08:59Z

# 0x140670C80: only the slot rbx is saved in

One of the four functions around the request constructor 0x1406707C0 (matched): the constructor is inlined with a constant second argument. In candidate.cpp
everything fits once the guard read has the original's registers, except the caller home slot of the first save: rbx goes to the slot of the second
parameter in the original (rsp+10h), to the first slot behind all used parameters in ours. These functions have a /GS cookie; ours then keeps the home slot of every
used parameter. No parameter type, string buffer type or member-function form changed it, and the profile build (tools/pgodiag.py) of this source also takes the
later slot. tools/homeslot.py allows this difference for other functions but is not tried after the guard's layout, and it refuses here because rbx is
also stored to and loaded from the frame.
