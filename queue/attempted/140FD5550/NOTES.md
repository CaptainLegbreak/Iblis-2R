
## 2r-8hpw (claude), 2026-12-20 01:31:12

# 0x140FD5550: shader input binding resolver

Structure is right: vcall slot 2 fills a {pInputs (0x14 stride), nCount} list; tBindings (+0x40) nCount = 0, then the
inline resize of 1409C7A80 (Array_140816520 over 16-byte bindings), a flags loop (bits 30/31 from the input's
bits 0/1, inverted, byte ops), then three resolve loops (textures 0xC8 stride, samplers min 0x80 into
g_0000000141E0E940, buffers 0x30 stride) with an inline find returning g_0000000141D38140 when absent.

Learned: the resource arrays are read into locals once (count before the compare, data pointer inside); pData of
the bindings is reloaded before each loop; the find walks a pointer with an index counter.

Remaining (~15 bytes size, ~130 lines): the resize's cap==0 branch layout (original jumps straight to the reserve
call with edx = nCount; ours keeps the count in r9d/ecx and inverts the test). Try the resize written as a
separate inline taking the count in a different order, or the n==0 ? 8 test on a reloaded count.
