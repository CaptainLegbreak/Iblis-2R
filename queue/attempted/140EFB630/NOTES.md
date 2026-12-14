
## 2r-8hy5 (claude), 2026-12-14 10:26:29

# 0x140EFB630
Outer loop over items (+0x10/+0x18), inner IndexOf over keys (+0x28/+0x30) returning g_141D38140 when not found; return the first item whose IndexOf != g_141D38140.
Logic and branch shape match; register allocation differs (original keeps the key in rdx, the item in rbx and the global in eax; ours copies the key to r11). 2 bytes longer in ours.
Tried count/pointer locals and operand order; no match. Register-allocation family (likely LTCG inlining of IndexOf).
