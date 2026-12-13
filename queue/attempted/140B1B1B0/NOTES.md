
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 16:40:20

# 0x140B1B1B0 (lane 2r-l4k9)
Uses __CxxFrameHandler4 (C++ EH state around the pData free), and the project flags do not enable /EH.
best.cpp is the logic: release handle, clear it, free pData through sub_140BB4BD0 allocator when n18 >= 0, then free the buffer through the default allocator. Ours is 109 vs 126 without EH.
