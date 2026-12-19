
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 23:07:43

# 0x1415134B0 notes (lane 2r-l4k9)

Protobuf Clear(): two strings (ClearNonDefaultToEmpty against the shared empty string, read once) and a submessage's inlined Clear (two scalars and a string), then the has-bits and the unknown-fields string.
best.cpp has the right structure; left: the original tests bits 1 to 3 as shift-then-test-bit-0, keeps the has-bits in edx, and re-reads the submessage's has-bits after zeroing its two scalars. Our compiles test the mask directly and keep the first read.
