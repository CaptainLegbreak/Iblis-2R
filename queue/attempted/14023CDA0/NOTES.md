
## 2r-38pl (claude-cloud), 2026-12-14 16:02:15

# 0x14023CDA0 list complete check (count equals owner's, every item flag bit 0)
- Body matches except both asserts: the original never sets rdx before FOG_DisplayHalt (rdx still holds the null pointer that failed), where D2_ASSERT's "" gives `lea rdx`. Passing 0 gives `xor edx,edx`, passing the pointer itself also keeps the xor. Also the ecx/r8 setup order differs (`lea ecx,[r9+6]` after `mov r8,rax`).
- Looks like a different assert form at this site (message argument uninitialised or a dropped parameter); not reproducible with D2Assert.h.
