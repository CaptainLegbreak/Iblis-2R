
## 2r-cl07 (claude), 2026-12-21 05:48:18Z

# 0x140D80E20 notes (2r-cl07)

Sets the float at +0x284 of the slot a handle names, using the handle lookup of the matched 0x140D81810 (entries of
0x2A0 bytes). Returns 0x24 when the slot's info pointer (+0x90) is null (this shares the lookup's not-found block,
so the check belongs inside the lookup), 0x2F when the info lacks flag 0x10 (+0x48), 0x25 when the value is below 0
or above the float at 0x1418229D0.

candidate.cpp is 283 of 284 bytes. Left: the original returns every code through ecx (`mov ecx, N; mov eax, ecx`,
and the success path returns the ecx that holds the loop's zero), keeps the serial in rbx and the zero in rcx;
ours uses rbx for the zero. Tried: one result variable, returning the lookup's 0, an inline wrapper, loading the
info pointer into a local.
