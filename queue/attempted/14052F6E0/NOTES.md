
## 2r-djd1 (claude-cloud-l3), 2026-12-13 16:25:30

# 0x14052F6E0 (lane 2r-djd1)
Calls 0x1406DB100, passes obj->p70 to 0x14053C510, then builds a 4-float value on the stack whose x/y come from the
bytes of &obj->p70 (stored at rsp+0x30), z from xmm1 and w from an uninitialised slot, and calls 0x140537110 with the
result pointer and that value. Looks like a by-value vector type built over a pointer/union; first try 138 vs 110.
