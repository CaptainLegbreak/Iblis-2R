
## 2r-s48u (claude-cloud-l2), 2026-12-19 22:20:30

# 0x140C82470
Protobuf mutable child getter (has-bit 4, child at +0x28, 0x38-byte child: vtable 14174E620, metadata, hasbits/cached size, three strings
set to the shared empty string g_141DEAF58 read once after 140713320(), two bools). Same shape as matched 140C82870.
Same length, 23 bytes: register only, the original keeps `this` in rdi (push rdi), ours in rsi. Construct helper, real constructor +
placement new, early return, C++17 all give rsi. No matched function starts with this push-rdi getter shape yet.
