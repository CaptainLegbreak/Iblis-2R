
## 2r-8hpw (claude), 2026-12-12 23:23:26

# Notes

Global buffer free at exit: if the sign bit of the capacity word is clear, free the data pointer through the
allocator's slot 4 (tail call). The same source as verified 0x1415B39A0 compiles to 72 bytes: after the tail call
it keeps an unreachable `mov rbx,[rsp+20h]` restore before the early-return epilogue, which this function (67 B)
does not have. Same open problem as the cmp-dtor family in tools/skip_list.txt. Tried: early return, a single if
with the call inside, signed `>= 0` test (63 B, different branch), a bool local, an explicit allocator local.
