Sibling of 0x1405C4480 (same source, own type id and target callee).
EnTT basic_any-style cast (139 bytes, a family of identical shapes at 0x1405C4480..0x1405C4A30 with different
type-id and target callees). What made it match:
- The type info zeroed through a constructor `nIndex(0), nId(0), tName()` with tName an aggregate (pointer, length):
  that gives the original's `mov [rsp+20], rbx` + `movups [rsp+28]` order. `= {}` on the aggregate gives movups first;
  a StringView constructor gives movdqu.
- `void* pObject = nullptr;` before the `if`, so the zero lives in rbx from the start.
- The second operation call reads the function pointer into a local first (`mov rax,[rdi]; call rax`);
  calling `pAny->pfnVtable(...)` directly gives `call [rdi]`.
