
## 2r-8hy5 (claude), 2026-12-14 01:18:00

# Protobuf ByteSize (two optional fields plus unknown fields, stores cached size at +0x14)

Same family as the earlier ByteSize releases: the original keeps the running
total in ebx and the has-bits word in edx (r8/edx live across the runtime call
0x140A6BCC0, an LTCG-only calling assumption). Our compiler must assume the
runtime call clobbers edx and reloads the has-bits, so the bytes differ.
