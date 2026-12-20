
## 2r-uct3 (claude), 2026-12-20 00:44:18

# protobuf ByteSize with volatile registers held across the runtime size helpers

The original keeps r8/r9/r10/r11 live across calls to 0x140A6CFB0 (and 0x140A6BCC0), which only LTCG's
knowledge of those callees allows. Same family as 0x1407408A0 in docs/notes/claude.md: it would need the helper
defined `static __declspec(noinline)` in the unit plus match.py support for an uncompared register-allocation
stub. Not attempted further; the C++ body is ordinary has-bits ByteSize with the varint length steps
(0x80, 0x4000, 0x200000, 0x10000000).
