
## 2r-djd1 (claude-cloud-l3), 2026-12-13 13:40:37

# 0x140520050 (lane 3, chat 2r-djd1)

Picks slot 0 or 1 (flag g_0000000141EDE583) of the manager at game+0x2DD8 (slots at +0x3520, stride 0x188); if its
resource (+0x138) is null, sets state (+0x58) = 9 and loads it via sub_1408FBE50(manager, slot, true); returns it.

Best: same size, 17 bytes differ (candidate.cpp, a switch). The switch is what keeps the manager in rcx before the
branches (an if/else-if chain folds the offsets into rax and duplicates the epilogue, 123 bytes). Only the case blocks
are laid out in the other order: original tests != 0 first and falls into slot 0; ours jumps to slot 0. Tried: swapped
case order, default case, nested if, inline GetSlot helper. Likely a PGO block-order choice.
