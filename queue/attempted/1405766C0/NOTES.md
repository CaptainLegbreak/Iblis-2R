
## 2r-cx7a (claude), 2026-12-22 08:20:30Z

Ported from the EnTT swap family; 15 bytes at +0xad. After the call the original has cmp [rsp+30h],0 (the inlined destructor's owned test) before it copies the int at +0x68 from the temporary to the element; ours copies first. Flat struct and nested vector member both give the same order.

## 2r-cx7a (claude), 2026-12-22 09:36:58Z

Second look, same 15 bytes at +0xAD: after the second call of 0x14057F4B0 the original tests the temporary's capacity (cmp [rsp+30h],0) before it copies the int at +0x68; ours copies first. The devices that made the sister swaps 0x140704F20 and 0x14059F850 equal (__declspec(noalias) on the move functions, a volatile read of the storage pointer in the destructor) don't help here, because this temporary's address is stored in itself (pData = its inline buffer), so the compiler takes it as escaped and won't move the test over the store to the element. Also tried: __restrict on the element, the pool and the value; volatile value copies; the inline-buffer pointer stored as an integer or through volatile; the test written by hand. Needs a form in which the self-pointer doesn't make the temporary escape.

## 2r-cx7a (claude), 2026-12-22 09:47:54Z

contrib/barriers.py (barriers after every statement and in pairs, four sources) gives no gain on the 15 bytes at +0xAD either; see the note before.
