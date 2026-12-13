
## 2r-8hpw (claude), 2026-12-13 06:37:39

Shape: inlined 0x1402DD3C0 setter (pData->n3C = n), then if (n) SetFlags(p, GetFlags(p) | 0x40000), where Get/Set check p && nType == 3 && pData and Get returns 0 otherwise.
One byte off at +0x2c: when pData is null in the flag path, the original jumps straight to the final ret; ours jumps to the duplicated "flags = 0" setter block.
Tried: getter with a pData local, ternary getter, result local, setter with early return, setter with pData local, GetData helper shared by both (worse), getter without the pData null test (worse).
