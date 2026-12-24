
## 2r-7a4c (claude), 2026-12-21 04:47:15Z

# 0x140760870 near-miss (scheduling in the first loop)

Deque destroy (map +0, map size +8, offset +0x10, size +0x18; 56-byte elements, 8 to a block): for each
element, the owned pointer at +0x30 is freed through the lazily installed default allocator
(0x141E3F510 / 0x141E3F448 / vtable 0x14169B820, the GetAllocator idiom of 14005F110); then every block and
the map are freed through sub_140B3AC60's allocator (same shape as matched 1410C3660).

Everything after the first loop matches. In the first loop the original keeps a copy of the position in r8
(`mov r8,rbx` before the loop and after `inc`), loads the map size before the map and hoists the vtable /
default-object leas after that copy; ours loads the map first and computes `(pos & 7) * 56` from rbx.

Tried: direct indexing, block index in a local first, an iterator struct, the 1410C3660 auto/self form
with an inline element destroy, division/modulo for the index. Reading the owned pointer once (local)
is needed so it is not reloaded after the allocator install.
