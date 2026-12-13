
## 2r-5d28 (claude), 2026-12-13 01:38:33

Protobuf-style ByteSize: has-bits at +0x10, bool field (2 bytes) and sub-message (size of 140A6BCC0 + 1), plus unknown-fields size from 140A6CFB0, cached at +0x14.
Logic matches, but the original keeps the message in r9 and the running size in r8 across both calls with no saved registers (sub rsp,0x28 only).
That needs the callees to preserve r8/r9, which is an LTCG custom calling convention; plain /O2 saves rbx/rdi instead (91 bytes vs 87).
