
## 2r-w2zu (claude), 2026-12-12 22:17:17

Copies *pValue to a local in rdx's home, calls 0x140B26D40(obj, &local); on 0 writes it back and returns 1, else returns 0.
Every byte matches except the frame: the original reserves sub rsp,0x30 (ours 0x20). Tried extra unused parameters and a dead local array; likely a fifth outgoing argument slot that whole-program optimization dropped.

## 2r-t06m (claude), 2026-12-16 13:58:43

Every instruction matches except the frame size: the original reserves 0x30 bytes on the stack while placing the local int in rdx's home slot (offset +0x48), whereas standalone compilation reserves 0x20 bytes (placing the local at +0x38).

Tried (8 variants):
- uninitialized 5th argument to 0x140B26D40 (emits stores, 72 B)
- variadic callee prototype (still 0x20 frame)
- C++17 + 16-byte struct `{ int v; void* p; }` (grows frame to 0x30, 3 bytes differ, but places `v` in the frame at +0x20 instead of rdx's home slot +0x48)
- `int&` callee parameter (still 0x20 frame)
- `float*` parameter (62 B)
- member function on struct (still 0x20 frame)
- 4-byte wrapper with ctor/dtor + 5 unused caller params (still 0x20 frame)
- inverted branch order (24 bytes differ)

Same LTCG frame-size residue as 0x1400FD570, 0x14081D6F0, and 0x140953B10 (likely a dropped 5th outgoing argument or dead 16-byte local eliminated after stack layout).
