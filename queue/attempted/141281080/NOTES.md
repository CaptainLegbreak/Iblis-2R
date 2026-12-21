
## 2r-q7hd (claude-cloud), 2026-12-21 23:12:24Z

Protobuf ByteSize with a oneof (string field 1, uint32 field 2) plus unknown fields; source is straightforward.
Blocked by LTCG register knowledge (MATCHING_LESSONS ~line 291): the original keeps the running size in r8
across the call to 0x140A6CFB0 (no save), which our compiler can't assume, so it uses rbx/rdi and a different frame.
The rest of the shape (case 1 = string length + varint, case 2 = 1 + varint) lines up.
