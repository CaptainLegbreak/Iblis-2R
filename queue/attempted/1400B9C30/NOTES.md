
## 2r-m2f4 (claude), 2026-12-16 15:08:28

# 0x1400B9C30: bounded copy of a name into a local 0x59-byte buffer, then forwards to 0x1400B98A0

Shape is settled: `char szBuffer[0x59]; sub_000000014005C850(szBuffer, szName, sizeof(szBuffer));` (the verified
strlcpy-style helper, inlined by LTCG) then `sub_00000001400B98A0(szBuffer, pContext, fValue, nValue)`. Frame, cookie,
xmm6 save, strlen loop, cmovb min and memcpy call all match; only 7 bytes differ.

Remaining diff: callee-saved register swap. The original keeps pContext (rdx) in rbx and the clamped length in rdi;
ours puts the length in rbx and pContext in rdi.

Tried (all the same 7-byte swap): the helper inlined as `inline` and `__forceinline`; a struct `Name` with a 0x59-byte
array and an inline ctor (local and temporary bound to const&); `Min<T>(0x58, strlen)` by reference and by value;
ternary vs `if` clamp, flipped comparison; a copy of pContext into a local; pContext as a reference; C++17.
A plain local array with a ternary clamp (not through the helper) adds a `__report_rangecheckfailure` check; a
hand-written strlen loop changes the size; array 0x60 changes the bytes.
Likely an LTCG IR-order effect on register assignment; next idea: different parameter types of the wrapper/callee
(e.g. pContext a `const` object pointer passed through another inline helper), or the wrapper as a static member.
