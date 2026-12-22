
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 02:54:30Z

# 0x14083C0A0 (lane 4, 2r-l4k9)

EnTT basic_any reference manager with an inline type index (generator: /mnt/project-files/d2r/lane4/genref.py, args <VA> u64 addr). After the matcher's PGO pass (thread-local index folded, static initialiser moved inline) every instruction agrees, but the result is 291 against 292: the pass removes our 2-byte jmp back from the initialiser and leaves the jump table at offset 0xFF, while the original aligns it to 0x100. The same one byte shows on 0x1408C72A0. This needs the PGO pass to keep the jump table 4-byte aligned (a matcher change); the source itself looks right.
