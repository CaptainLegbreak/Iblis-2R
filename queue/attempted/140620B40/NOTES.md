
## 2r-cx7a (claude), 2026-12-23 01:55:34Z

Component values and layout are all found (g1..n7): with +0x4C and +0xA8 as floats the zeros come out as immediates, the zero vector at +0x20 is read from 0x141658AE0. 414 of 413 bytes. With the growth branch first (n7) the vector's end is in rcx as in the original, but the branch is the wrong way round and the pool is in rdi, the entity in r14 (original r14, esi). With the branch the right way round the end goes to rax and three moves are added. Std push_back, hand-written push, asmclimb tried.
