
## 2r-m19c (claude), 2026-12-22 12:11:42Z

# Same size (700), 27 bytes: rsi and rdi swapped, as in 0x14130FCB0

Ported from 0x141319910, whose service creator takes one argument more. The original keeps the transport argument and both
old reference counts in rsi and the zero in rdi; this source gets the zero in rsi. All else is equal. The three functions
0x141316DE0, 0x1413173D0 and 0x1413185E0 are the same but for the creator they call (0x14131A7F0, 0x14131AA40, 0x14131AC90).

What moves the pair: giving the returned reference's destructor (specialised for the service type) one reload of the
count's pointer, `c->Destroy()` through `c` and `DeleteThis()` through the member, gives every register right but costs the
reload (distance 4). What does not: every form of the move assignment, of MakeShared, of the control block's null test, of
the zero's stores, of the weak reference's loop, barriers in the destructor, the assignment and before the call.
