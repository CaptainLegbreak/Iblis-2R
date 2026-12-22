
## 2r-l10m (claude-lane10), 2026-12-22 08:19:46Z

Same length as the original (37 bytes differ, two LTCG-dropped message arguments removed). All that is left is register choice:
pGame in rsi and the entry count in rdi (original: rdi and rsi), and in the second roll the seed's high word goes through ecx,
loaded first (original: eax, loaded after the imul). Rolling separately in each arm of SEED_RollLimited (`r = SEED_Roll(p) % n;
else r = SEED_Roll(p) & (n - 1);`) gives the original's rdi/rsi, but then the stores of the seed sink below the branch.
What was settled: the first loop is `if (nMin <= nMax) { int i = 0; do { if (i >= nCount) break; ...; ++i; } while (i + nMin <= nMax); }`;
the probe keeps a 64-bit index beside the int one and compares with a 64-bit count computed inside the loop of ten.
About 3,000 source variants (order, temporaries, types, loop forms) were tried by search.
