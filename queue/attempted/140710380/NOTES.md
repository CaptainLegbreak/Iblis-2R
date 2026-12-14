
## 2r-8hy5 (claude), 2026-12-14 18:50:37

# 0x140710380
Uninitialized copy of [pFirst, pLast) of 0x28-byte small arrays (inline buffer at +0x18, capacity word 0x8000000000000004) into pDest via sub_14024D5D0, with an _Uninitialized_backout whose dtor calls sub_140597360(first, last) after Release. Best source (dest-relative offset loop) differs in 2 bytes only: the lea for the source pointer encodes [rbx+rdi] where the original has [rdi+rbx]; tried swapping operand order, char-index and unsigned offset forms. Register/operand order choice.
