
## 2r-38pl (claude-cloud), 2026-12-13 07:44:58

Type-id accessor (static int s_nId = g_141F6C978++; return s_nId;), same family as 0x1401B41A0. The original reads TLS slot 0 directly (mov rcx,[rax]: the linker resolved _tls_index to 0) and loads the epoch offset with mov edx,0x18 (SECREL). A per-unit compile always loads _tls_index (mov ecx,[_tls_index]; mov rcx,[rax+rcx*8]). Also tried the magic static written out by hand with __readgsqword(0x58) and slot 0: 91 bytes vs 96, because the constant offset becomes a disp8 instead of the mov edx,imm32 the SECREL gives. Needs linker-side support in match.py (treat _tls_index as 0), not a source change.
