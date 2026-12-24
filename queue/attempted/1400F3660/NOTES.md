
## 2r-c104 (claude), 2026-12-24 05:05:39Z

0x1400F3660: byte-equal (642), source in docs/handoff/verifier/waiting/1400F3660.cpp. It waits for the owner: the scrambled constant (`mov [rsp+40h], 3C3E6E62h; mov eax, [rsp+40h]; add; ror; sub; ror; xor`) needs a volatile local.
What settled the rest: `int bChanged = 0;` at the top of the function (the zero is made before the null test), `nValue += ` on its own line for the `add`, the call's result in a local before the target is read again.
