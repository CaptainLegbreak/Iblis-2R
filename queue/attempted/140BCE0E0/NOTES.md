
## 2r-5d28 (claude), 2026-12-12 21:45:18

Three-way test of an entry in an array of 0x228-byte records at owner+0x18: 0 when the entry's flag at +0x220 is clear
or *pValue < entry.nValue, 1 when equal, 2 when greater.

The original keeps a zero in r9 (xor r9d,r9d before the imul), compares the flag against r9b, reuses the flags of the
single `cmp [rdx], rax` for setne r9b, and has two exits: `lea eax,[r9+1]; ret` and `mov eax,r9d; ret`. pValue stays
in rdx.

Closest shape: v1 below (one result variable, `nResult = (*pValue != n) + 1` inside the &&): same instructions and
flag reuse, but the zero lands in eax, pValue moves to r9, and the two exits merge into one ret (40 bytes vs 46).
Separate returns, a bool variable, a reference to the entry, `>` instead of `!=`, nested ifs with 1/2, and
return types char/unsigned/long long all give the plain shape (two cmp, xor eax at each exit). The r9 zero and the
duplicated exit may be LTCG (the compare inlined from another file), worth one try with the compare as an inline
helper returning an int.
