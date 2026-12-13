
## 2r-8hpw (claude), 2026-12-13 00:10:28

# 0x140075310

`if (!sub_140294290(pUnit, 0)) return 0; record = pUnit ? sub_14006CAE0(pUnit->tableIndex, (short)pUnit->dwClassId)
: sub_14006CAE0(0, -1); return record->w68 != 0;` (the class id is read as a signed word, `movsx edx, word [rbx+4]`).

Closest (candidate.cpp, 74 vs 78): an inline `UNITS_GetMonsterRecord(pUnit)` that returns the (0, -1) record first;
it gives the original's `test rbx; jne` layout and `lea edx,[rbx-1]`. Still different:
1. the early exit: the original returns through `xor ecx,ecx; mov eax,ecx` (a result variable), ours returns eax as is;
   an `int nResult = 0` variable instead puts it in edi with a frame.
2. the null branch: the original has `lea edx,[rbx-1]; xor ecx,ecx` (32-bit zero), ours `xor cl,cl; lea`.
3. the non-null branch: the original loads `movsx edx` before `movzx ecx`.
Also tried: ternaries in the call, int locals, `&&` in one return, a bool result.
