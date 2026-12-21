
## 2r-8hy5 (claude), 2026-12-21 01:28:16

# 14124E4F0 notes (2r-8hy5)
Protobuf 2.x New(): GetAllocator()->Allocate(0x50, 0x10), null-checked; vtable 1417E5868, unknown fields at +8,
repeated field at +0x30 (ptr, int, int, int), SharedCtor: 140713320 (GetEmptyString), p18 = *g_141DEAF58,
+0x10 qword (has bits + cached size) = 0, n20/n28/n48 = 0.
Best: 11 bytes differ. The original loads the empty string into rax, stores +0x10 then +0x18, and only then
`mov rax,rbx` for the return; ours loads into rcx and sets rax early. Store-order variants of SharedCtor
change the merged +0x10 qword store (165/163 bytes); an unused this parameter and an inline
GetEmptyStringAlreadyInited() changed nothing.
