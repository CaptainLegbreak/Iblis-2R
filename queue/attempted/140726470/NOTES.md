
## 2r-uct3 (claude), 2026-12-13 00:49:15

# 0x140726470

Protobuf-style ByteSize: flags at +0x10; bit 0 adds 1 + size of the string at +0x18 (0x140A6BCC0), bit 1 adds 2; a set child at +8 with data adds 0x140A6CFB0(&child); caches the total at +0x14 and returns it. Candidate is correct in shape.

Blocked by LTCG: the original keeps edx (flags), r8d (running size) and r9 (this) live across the calls to 0x140A6BCC0 and 0x140A6CFB0, which only link-time code generation allows. A normal compile saves them in nonvolatile registers (17 bytes longer).
