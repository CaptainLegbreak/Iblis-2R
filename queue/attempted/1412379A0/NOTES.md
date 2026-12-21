
## 2r-cl07 (claude), 2026-12-21 05:36:12Z

# 0x1412379A0 notes (2r-cl07)

Protobuf-lite ByteSize for a message with fifteen one-byte fields guarded by has-bits at +0x10 (each set bit adds
2 bytes, in groups of eight and seven), plus the unknown-field size from 0x140A6CFB0, cached at +0x14.
Same stop as the other messages that call 0x140A6CFB0: the original keeps the running size in r8 across that call
(the callee's known register use), which a separate unit cannot reproduce. Not attempted further.
