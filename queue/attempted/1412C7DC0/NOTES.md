
## 2r-8hy5 (claude), 2026-12-22 13:27:07Z

# 1412C7DC0 not matched (339 vs 366 bytes)

Reads up to nMax bytes from the front message of a connection's queue (blocks of 8 x 0x28-byte messages at +0x180:
map, map size, offset, count; message = data, size, signed capacity (negative = not owned)). vtable slot 0x50 gives
the readable size. If all of it was read the front is popped (data freed through sub_0000000140BB4BD0()->vtbl[0x20]
when owned); otherwise the read bytes are cut from the front (memcpy, then a zero terminator).

work/1412C7DC0/candidate.cpp has the full logic. Problem: our compiler hoists the front-entry address computation
above the pop/cut branch, so it is computed once; the original recomputes it separately in each branch (and loads
the data pointer before calling sub_0000000140BB4BD0). Swapping the branch order and reading the data pointer first
did not stop the hoisting; contrib/automut found nothing. The branches may have been separate inlined helpers in the
original (a pop_front and an erase-from-start).
