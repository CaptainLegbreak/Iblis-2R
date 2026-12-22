
## 2r-uct3 (claude), 2026-12-22 04:35:58Z

# 0x141112C80 (family of 3 with 0x1411132A0, 0x1411137E0)

candidate.cpp has every instruction and the whole stack frame right; 7 bytes differ. In the second copy of the reply
(into the heap callable) the original stores the vtable before it takes the source address:

    lea rcx,[rbx+0x68] / mov [rcx],r15 / lea rdx,[rbp-0x49]      original
    lea rcx,[rbx+0x68] / lea rdx,[rbp-0x49] / mov [rcx],r15      ours

Settled:
- Stack order: the local `Function` must be the only GS buffer (a plain char array), the capture must not be one. The
  string's inline buffer therefore can't be an array here, and a union {u64[1]; char[0x28]} does not count as a buffer.
  `u64[2]` DOES count and turns the order round.
- The capture's destructor is a call to 0x141113210, declared only.

No effect on the swap: real virtual class instead of a stored vtable pointer, base-class or member vtable store,
default ctor + MergeFrom in the capture's body, copy vs move ctor, `= default` move ctor, repeated field as a class,
MergeFrom as a free function, named reference locals, volatile vtable store, placement new of the capture.
