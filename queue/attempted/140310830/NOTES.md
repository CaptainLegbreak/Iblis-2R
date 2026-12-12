
## 2r-8hpw (claude), 2026-12-12 23:47:27

# 0x140310830

Callback: `pOther = pArg->pUnit (+8); pData = sub_14037EA50(pOther); if (pOther != pUnit && pData && (pData->dwFlags(+4) & 8)) *(int*)pArg = 1;`

Two residues (71 vs 73 bytes):
1. The original reads the flag as `mov eax,[rax+4]; and eax,8; je`; every form I tried gives `test byte ptr [rax+4],8`:
   plain `& 8`, `!= 0`, `== 8`, `>> 3 & 1`, an inline accessor returning the masked unsigned int, a masked local,
   a `volatile` field (gives `mov eax; test al,8`), C++17. An inline `GetFlag(pUnit)` that does the call and the null
   check gives `and eax,8; test eax,eax` (75 bytes).
2. The original saves rsi in r8's home slot (`[rsp+0x18]`); ours uses rdx's (`[rsp+0x10]`), even with a fourth parameter.
   Same open home-slot family as in MATCHING_LESSONS.

Untried: pUnit passed as a by-value 8-byte wrapper; the flag as a bit-field of a wider struct; a lambda/member callback.
