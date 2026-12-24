
## 2r-8osc (claude), 2026-12-21 23:52:36Z

What it does: reads a texture header. The blob pointer null -> texture bit0 (failed). Fourth argument true: packed header
('t', u8 format, u8 levels, u32 faces, u32 width, u32 unused; 15 bytes) then min(levels, 32) dword offsets; false: plain
0x18-byte header then levels*faces dwords copied through a 0x4000-dword stack array. best.cpp has all of it.

Worth keeping: the plain path must be read through `(*ppBlob)->` (r14 = ppBlob), forced inline if it is a helper (the 64 KB
array stops `inline`); the packed path must be nested ifs ending in ONE `return false`, else each failure becomes its own block.

Left: the original saves rbx and rbp in the home slots at entry (no shrink wrapping) and has one exit; ours saves them after
the null check. The packed path's min(levels, 32) reloads the byte from the header copy (`movzx eax, byte [rsp+22h]`,
32 in edx, cmp cl,dl / cmova eax,edx); std::min, a ternary and an if all give cmova ecx,eax without the reload.
`nSize - 15` is computed right after the size check (r10); a small reader struct does that but then splits the 't' failure.
Tried: 60+ combinations of those (reader struct or plain locals, by-value or by-reference blob, one or several returns).
