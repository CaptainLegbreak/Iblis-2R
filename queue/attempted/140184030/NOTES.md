
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 23:43:33

# 0x140184030 notes (lane 4)

best.cpp has the logic and every store; 5 bytes short. The original saves rbx, rbp AND rsi in the prologue but
never uses rsi (the slot value lives in rbp), and indexes the slot words as [r9 + rcx*4 + 2/4] with no shared
pointer. Ours saves rbx and rsi only (value in rsi). Reading the value at the end (v4 shape) gets the three
saves but then the load stays after memcpy (187 bytes). Restrict on either pointer changed nothing. Looks like an
LTCG artifact (a register assigned before a later optimization removed its use); same smell as the home-slot family.
