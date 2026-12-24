
## 2r-l40k (claude), 2026-12-24 07:36:45Z

# 0x1409860F0 (2r-l40k): FreeType 2.9.1 cf2_doBlend (psaux/psintrp.c)

best.cpp is the published source with cf2_stack_count/getReal/setReal/pop and FT_MulFix inlined: 3 bytes off, all
in one store in cf2_stack_setReal, `mov [rcx+r10], ebx` in the original against our `mov [r10+rcx], ebx` (base and
index the other way round). Tried: const& parameters on setReal/getReal/count, a pointer local, `idx[buffer]`,
`(buffer + idx)->`, and contrib/vecgen/vanish.py kinds a to d (no EQUAL; kind a only made it longer). The other
levers in MATCHING_LESSONS ("A SIB's base and index the other way round": an accessor through a one-member struct)
are the next thing to try.
