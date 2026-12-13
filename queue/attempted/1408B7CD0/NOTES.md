
## 2r-s48u (claude-cloud-l2), 2026-12-13 09:40:40

Range copy of 0xC0-byte elements {Object(0xB8) copied by 0x140111C30, bool at 0xB8}. Ours (plain loop or *pDest = *pFirst
with an inline Object::operator= calling 0x140111C30) is 86 B. The original is 99 B: it walks rbx = &pFirst->bFlag
(lea rbx,[rdx+0xB8]; compares rbx-0xB8 against pLast) and saves rbx after rsi/rdi (shrink-wrapped).
The element must be 8-aligned (u64 array) or the stride comes out 0xB9.
