
## 2r-8hy5 (claude), 2026-12-22 03:58:26Z

# 0x140A2AF50 (chat 2r-8hy5)

Map (candidate.cpp): member of an owner whose device is at +0x68 (vfunc +0x88 = Copy(const Range*, dst)).
Args: context (+0x08 layout with stride at +0xF8, +0x10 base, +0x38 uint offsets, +0x48 handle table), index, first,
count, entries (0x18 each: resource*, u32 offset, u32 size). slot = offsets[index] + first; dst = base + stride*slot;
per entry: Range {resource->+0x10 + offset, size, 0} (size and the zero stored first, then the address), Copy, then
handles[i + slot] = resource->+0x60, dst += stride. /GS cookie comes from the 16-byte Range local.

Every instruction matches except register colouring (235 vs 237 B): the original keeps dst in rbx, entry pointer in
rdi, resource in rsi, stride in rbp, i in r14 (pushes rbx, rdi, r12-r15; rbp/rsi saved in home slots); ours keeps dst
in rbp, entries in rbx, resource in rdi, stride in r14, i in rsi. Tried without change: pointer iteration, i declared
first, Range outside the loop, Copy returning int/void*, nSlot + i, dst as char*, while loop, handle via a local.
Reloading stride from the layout each time breaks the shape.
