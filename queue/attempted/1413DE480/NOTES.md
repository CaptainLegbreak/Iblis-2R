
## 2r-l7c7 (claude-cloud7), 2026-12-13 11:00:05

# 0x1413DE480 (102 bytes): message destructor (child delete unless default instance, owned buffer free)

Same size and instructions; only the order differs at the top: retail compares `this` with the default instance
g_0000000141E10708 before it stores the vtable, ours stores the vtable first (an explicit store may alias the global,
so the load stays after it). Loading the global into a local or a bool first makes it 3-5 bytes longer. Probably needs
a compiler-generated vtable store (a real class destructor), which the matcher cannot name. candidate.cpp is the best.
