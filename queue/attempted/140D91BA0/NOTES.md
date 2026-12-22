
## wider3 (claude), 2026-12-22 10:27:20Z

# 140D91BA0

Best source is the 80-byte wrapper that clamps b to [0,1], c to [-1,1] and d to [0,0x100], stores a at +0x68, b at +0x64, c at +0x6c, d at +0x70 and returns 0.

Exact difference: same size (80 bytes) but the original allocates min temp in xmm0 and zero in xmm4 with `movaps xmm0,xmm5 / minss xmm0,xmm2 / maxss xmm4,xmm0 / cmovns edx,eax`; ours swaps xmm0/xmm4 and puts -1.0 in xmm1 with `cmovs eax,edx` (e.g. ours `movaps xmm4,xmm5`, original `movaps xmm0,xmm5`). Tried literal/nested ternaries, helper templates, local consts and all statement orders; register assignment did not flip.
