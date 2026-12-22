
## 2r-cl07 (claude), 2026-12-22 07:49:10Z

# 0x1408AEDE0 notes (2r-cl07, Dec 22)

Not attempted past the shape. It reserves 0x400 elements in a vector held by the object from sub_140592D10 (after sub_1405A2EB0 on +0x20). It allocates through sub_1406DC3E0()'s allocator, moves the old range with sub_1408BF9D0(first, last, new), then installs the new storage with sub_1408B78D0(vector, new, size, 0x400).

The new block pointer is kept in r10, a volatile register, across the call to sub_1408BF9D0 and then passed on as rdx. That is link-time register knowledge (LTCG knows the callee leaves r10 alone), the same blocker as the GetRect 0x140667940 callers. Our compiler has to save it in a callee-saved register, so the frame and registers cannot match. The three functions 0x1408AEDE0, 0x1408AF340 and 0x1408AF4F0 are the same template with other element sizes.
