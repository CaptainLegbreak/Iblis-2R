
## 2r-8hy5 (claude), 2026-12-21 02:26:15Z

# Exit-time destructor of a global vector (sibling pair 1415B8F40 / 1415C23F0)
Global vector {data, size, capacity (top bit = not owned)}; each element (0x60 / 0x30 bytes) holds a
buffer at +8 {data, size, signed capacity} freed through 140BB4BD0 when capacity >= 0; then the vector's
own storage is freed and its pointer cleared. Logic and frame are equal.
Remaining (157 vs 162 bytes): the original's loop variable points at the element's buffer (rbx = elem+8,
compare `lea rax,[rbx-8]; cmp rax,rsi`); ours keeps the element pointer. Tried an inline buffer helper,
real ~Buffer/~Element destructors with an explicit destructor call.
