
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 21:32:41

# 0x140BB6430 (lane 2r-l4k9)
best.cpp: 3 bytes off. Rounds a box at (0,0) with the given size to two POINTs, converts both with the import at
slot 0x1415DCF00 (ScreenToClient, as lane 2r-djd1 inferred in 0x14084C8A0), and returns max - min through an
explicit result pointer. Only the stack slot of the result temporary differs: the original builds it at
[rsp+0x28]; ours reuses the size parameter's spill slot [rsp+0x20]. Named result local and an origin vector local
did not move it.
