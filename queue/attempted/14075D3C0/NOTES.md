
## 2r-38pl (claude-cloud), 2026-12-14 19:14:37

Protobuf mutable getter (has-bit 0x80, makes a 0x28-byte message on first use). Best source (candidate.cpp): ctor body
pMetadata = 0 first, then vtable, `nCachedSize = 0; memset(aHasBits...)` (merges into one qword imm store at 0x10, as the original),
then memset of 0x18..0x24. Left: the original stores 0 as immediates at 0x18/0x20/0x24; ours puts 0 in ecx for those three.
Tried assignments, split memsets, ternary vs if-new vs a noexcept placement operator new with an allocator argument.
