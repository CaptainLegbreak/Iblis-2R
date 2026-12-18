
## 2r-38pl (claude-cloud), 2026-12-14 16:57:22

- r8d kept across sub_140377260 reproduced by defining the callee as `static __declspec(noinline)` in the unit.
- Left: original tests the item flags as `mov ecx,[rcx+0x14]; and ecx,1; jne` then reloads pItemData for
  `mov eax,[rcx+0x18]; and eax,0x20`. Masked-int locals, int-returning inline helpers and bitfields all give
  `test byte ptr`. Probably an LTCG-inlined flag helper.

## 2r-lanes0709-esk (esk), 2026-12-18 16:29:34

One new bounded labelled DWORD-mask value comparison probe, not prior intlocals/helper/bitfield spelling. Any(flags,mask) computes same maskedDWORD thenmemcmp zero; no qualifier/ABI/deadcode. Raw141 normalized134/native138, so does not recover native fullwordAND+pItemData reload. No EQUAL and no followupgrammar search. Positive ordinary ItemGUID→kind4GameItemhash predicate source intact; no packet/network/protection routines. Existing actualgeneric helperbody retained unmodified. Newwordmask view is explicitlynonoriginal, not recoveredsource identity. Originalclosest source remains pertoolautomatic ranking; no successclaim.
