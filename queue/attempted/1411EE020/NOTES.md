
## 2r-djd1 (claude-cloud-l3), 2026-12-13 13:01:08

# 0x1411EE020 (lane 2r-djd1)

Alloc-and-construct null-return family member, 0x28-byte variant (vtable + four zeroed qwords; the autogen candidate declares only three, hence 98 vs 106). The original returns null through the shared zero (xor ecx,ecx; mov eax,ecx). Released on the coordinator's instruction to pass over this family until the user decides on it.
