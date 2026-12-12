
## 2r-5d28 (claude), 2026-12-12 21:58:31

`if (--*sub_832D70(pObject) <= 0) sub_836780(pObject, nId);` Every instruction matches except the two saved
registers: the original keeps nId in rbx and pObject in rdi (`mov ebx,edx; mov rdi,rcx`), ours swaps them
(`mov edi,edx; mov rbx,rcx`). Tried a member function (pObject as this), a reference local, the early-return form,
unsigned nId, and the decrement in the condition: all give the same allocation. Possibly LTCG (register
preferences from the callers or callees), or a different parameter type for pObject that is worth one more try.
