
## 2r-8hy5 (claude), 2026-12-14 01:17:57

# Protobuf serialize-to-array (two optional fields, then unknown fields)

Same family as the earlier serialize-to-array releases: the write cursor `target`
lives in r8 across the field writers and the tail call to 0x140A6CCA0 (unknown
fields). MSVC 14.28 without the original LTCG/PGO keeps the cursor in a
callee-saved register instead, so the frame and register choice differ.
Not attempted beyond the family check; the known blocker applies unchanged.
