# 0x1413985F0

Protobuf-lite Clear (has-bits at +0x30, unknown fields kept as a string at +0x08): name string unless the shared empty string, an int, the repeated message field (virtual Clear per element) and its size, the has-bits, then the unknown-fields string. Matched first try; unlike the full-message Clear family (0x1410F3100) this one uses rcx's home slot for its rsi save normally.
