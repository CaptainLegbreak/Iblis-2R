
## 2r-cl07 (claude), 2026-12-22 07:11:44Z

# 0x140EEBB40 notes (2r-cl07, Dec 22)

Fills a request's slice of an index buffer {data +0x10, index capacity +0x18, vertex capacity +0x1C, 32-bit flag +0x20}. The request is {mesh, vertex offset +0xC, index offset +0x10, max groups +0x1C}; the mesh is {index source +8, base vertex +0x1C, base index +0x20}. The group count is min(free indices / source+0x10, max), and the groups that fit the vertex range are min(free vertices / source+0xC, count). It calls the source's 16-bit (vtable +0x20, base truncated to a short) or 32-bit (+0x28) writer, then memsets the groups that did not fit, starting at the slice start, which it reloads after the call.

candidate.cpp has every block. The original reads the index capacity twice (cmp [this+0x18],0 for the empty test, then loads it again for the subtraction), which also changes the register roles (this in rsi, request in r14, index step in ebp). MSVC here CSEs the two loads. A volatile read of the first test gets the reload and the right registers, so the shape is right, but it is not original source and still 5 bytes long. An inline HasRoom() helper did not stop the CSE. Try reading the capacity through a different accessor or type in the empty test.
