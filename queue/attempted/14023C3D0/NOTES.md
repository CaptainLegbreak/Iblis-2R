
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:54:17

# 0x14023C3D0

Asserts the unit, then walks the list at unit->+0x18->+0x78 (next at +0x08) for the entry whose info (+0x20) has id (+0x2C) equal to the key's id taken as a byte (key +0x04, 0xFF with no key; the int is kept and truncated at the compare). Returns that info only if the entry's +0x10 is set, else null; null when nothing matches.

Logic settled (111 vs 110 once the assert's "" setup is dropped). Retail keeps the node in rcx and the info in rax, so the hit path needs no final move, and its not-found path is `xor edx,edx; mov eax,edx` (the shared-zero null return seen in the alloc family). Ours keeps the node in rax and adds `mov rax,rcx`.
