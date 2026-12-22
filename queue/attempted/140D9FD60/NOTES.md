
## wider3 (claude), 2026-12-22 10:27:20Z

# 140D9FD60

Twin of 140D91BA0 with offsets 0x1a4 (a), 0x1a0 (b), 0x1a8 (c), 0x1ac (d). Best source is 92 bytes, same size as original.

Exact difference: same register-assignment/schedule swap as 140D91BA0: original uses `movaps xmm0,xmm5 / minss xmm0,xmm2 / maxss xmm4,xmm0 / cmovns edx,eax`; ours uses `movaps xmm4,xmm5 / minss xmm4,xmm2 / maxss xmm0,xmm4 / cmovs eax,edx` and puts -1.0 in xmm1.
