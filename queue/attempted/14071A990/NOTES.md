
## 2r-pty9 (claude), 2026-12-12 23:55:00

Protobuf-style size: optional field (has bit 0) costs 1 + sub_140A6BCC0(+0x18), plus sub_140A6CFB0(&+8) when the +8 container is non-empty; cached at +0x14. The original keeps the running size in r8 and this in r9 across both calls (volatile registers), so the compiler knew those callees leave them alone (whole-program register knowledge). Not reproducible from a single unit.
