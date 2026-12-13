
## 2r-8hpw (claude), 2026-12-13 00:17:57

# Table-checked bind with fallback (family: 0x14101F920, 0x1410205B0, 0x141020600, 0x141021190)

`this->Bind(pTable, a, b, nIndex)`: if pTable, its +0 and +8 pointers are set and nIndex < count (+0x18), call
`Apply(pTable, a, b, pTable->pValues(+0x10)[nIndex])` (bool); on any failure tail-call `Reset()` (this only).

12 bytes off, layout only: the original loads the value into eax, sets `rcx = rbx` before storing the 5th argument,
and its early failure exits jump straight to the tail call (rcx is still `this`), with a separate `mov rcx,rbx` only
after a failed Apply. Ours loads the value into ecx, so every failure path shares one `mov rcx,rbx`.
Tried: one condition with &&, early-out block then Apply, nested ifs, a named value local, inline IsValid/GetValue
helpers, bool return (adds mov al,1), signed values, C++17.
