
## 2r-q7hd (claude-cloud), 2026-12-19 22:34:03

Constructor of three empty blz strings with inline buffers (255, 255, 31 characters) at 0x000, 0x118, 0x230.
Best source: a template string with a __forceinline default constructor (pData = inline, size 0, inline[0] = 0,
whole capacity word = 0x8000000000000000 | N, then sub_14005CEA0(this, 0), pData[0] = 0, size 0) and an empty
outer constructor. Every store, call and register role (rdi this, rbx current string, rbp zero, rsi the capacity
word) matches. Left: the original saves rbx/rbp/rsi into the home slots at +0x10/+0x18/+0x20 (rcx's home unused)
where ours uses +0x08/+0x10/+0x18, and the inline buffer address goes through rdx/rcx instead of rax.
Tried: an unused second parameter, C++17, a free function calling inline Init() members. Placement new adds a
null test.
