
## 2r-7a4c (claude), 2026-12-21 05:59:07Z

# 140D7F8F0 — handle lookup (140D7FA20 FindEntry template) then read the slot's int at +0x194 into *pValue

candidate.cpp: 285 bytes against 293. Codes: lookup error -> *pValue = 0 (when given) and the code;
no pValue -> 0x25; slot +0x90 null -> 0x24; else *pValue = slot +0x194, 0.

Left:
- the original returns every code through ecx (`mov ecx,0x25; mov eax,ecx`, and `mov ecx,edi; mov eax,ecx`
  for 0 with edi the zero register), so one result variable flows to one (tail-duplicated) return; ours
  returns constants directly (lea eax,[rdx+37], xor eax,eax);
- the slot index sits in r9 and the list head in r10 in the original (swapped in ours).
Tried: early returns, a single result variable with if/else (same 285), `return nError` on success, a 64-bit
handle parameter for FindEntry (140D80680 form), with and without the entries out-parameter.
