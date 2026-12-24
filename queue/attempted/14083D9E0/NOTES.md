
## 2r-cl07 (claude), 2026-12-22 07:49:10Z

# 0x14083D9E0 notes (2r-cl07, Dec 22)

Not attempted past the shape. It reserves 0x400 elements in a vector held by the object from sub_140524380 (after sub_140534580 on +0x20). It allocates through sub_14066C7B0()'s allocator, moves the old range with sub_14084E4D0(first, last, new), then installs the new storage with sub_140846450(vector, new, size, 0x400).

The new block pointer is kept in r10, a volatile register, across the call to sub_14084E4D0 and then passed on as rdx. That is link-time register knowledge (LTCG knows the callee leaves r10 alone), the same blocker as the GetRect 0x1405F8000 callers. Our compiler has to save it in a callee-saved register, so the frame and registers cannot match. The three functions 0x14083D9E0, 0x14083DF40 and 0x14083E0F0 are the same template with other element sizes.
