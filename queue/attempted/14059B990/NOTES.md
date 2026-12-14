
## 2r-8hy5 (claude), 2026-12-14 10:59:39

# 0x14059B990
Counted copy of the handle at +8 (pointer, block with refcount at +0xC, int), moved-in 16-byte pair by value,
call sub_0000000140556680(&copy, pair), then the copy's release. Every byte matches up to the release, where the
original tail-jumps to the block's slot 3 (0x18) and ours calls it and returns (the copy's address escapes to the
callee). Tried a non-pure slot, a by-value pair parameter, nested ifs in the dtor and a temporary; no tail jump.
