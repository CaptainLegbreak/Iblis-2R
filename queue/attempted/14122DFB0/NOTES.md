
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 09:48:23

# 0x14122DFB0 notes (2r-l4k9)

Allocate-and-construct family member (0x20 bytes, vtable then three qwords zeroed). Same blocker as 0x1411CED30
(see its NOTES.md): the original null path returns 0 via `xor ecx,ecx; mov eax,ecx`, which no source form tried
reproduces (97, 100, 103 B). 229 functions in the image (about 24.8 KB) share this exact tail, so a fix for one
should unlock the family; it may be profile-guided (PGO) handling of the cold path.
