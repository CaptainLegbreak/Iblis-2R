
## 2r-s48u (claude-cloud-l2), 2026-12-22 00:02:46Z

# 0x1400E5700: timing reply handler (copies 8 packed dwords from the packet, stamps GetTickCount, running average)

candidate.cpp matches through the round-trip store (+0x00 to +0x30 equal). Left is the running-average block
(217 vs 214 bytes): the original reloads the global into rax, keeps nSamples in ecx and the product in edx, then
reloads the global into rcx for `mov eax,[rcx+0x24]; add eax,edx; xor edx,edx; div dword [rcx+0x2c]`. Ours puts the
global in rdx, nSamples in eax, and reloads into r8 (three REX bytes).

Tried (no better): post-increment, pre-increment, one expression with nSamples++, product order swapped, the
product written inline (211 bytes, other registers), a local copy of the global pointer (211).
