
## 2r-8hy5 (claude), 2026-12-22 10:29:10Z

# 0x14059FE00 (removes item nIndex of a vector of 0x18-byte items by moving the last one in: swap and pop)

Item = {shared pointer (object, RefCount_0000000140847080), int 0x10, bools 0x14/0x15}. candidate.cpp: the last item
moved into a local, assigned over item nIndex (0x140097000 for the pointer, then the fields), the last item's count
released, the end pointer moved back, the local destroyed. 18 bytes differ, all in the local's destruction.
The element's release keeps the count read once in rbx (a helper taking the count matches it); the local's release in
the original reads the member three times: once for the test and the use decrement, again for Destroy and the weak
decrement, again for DeleteThis (reloads after each interlocked op, not after the virtual call). Ours (member read each
time) reloads after Destroy too. Tried: a local copy (255), MSVC-style Decref/Decwref members (255), a mixed form (262).
