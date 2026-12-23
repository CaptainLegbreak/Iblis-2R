
## 2r-l33k (claude), 2026-12-23 22:39:17Z

# 0x140313E00 PLRSAVE_ReadLegacyItemData (lane 2r-l33k)

Same size as the original; 12 bytes differ, all in one spot (+0x33f, the ear path right after
DATATBLS_GetItemIdFromItemCode('ear ')): the original emits `lea rcx,[rbp-0x30]; mov [rbx+6],eax; mov edx,3`,
ours `mov edx,3; mov [rbx+6],eax; lea rcx,[rbp-0x30]`. Everything else is equal.

What it took (keep these):
- D2R signature (unsigned char nVersion, D2SavedItemStrc*, unsigned char* pData); ear names hold 61 chars of 8 bits
  once nItemFormat > 0x61, else 16 of 7.
- 0x1407CD480's bit count must be 64-bit (`unsigned long long nBits`): that is what gives `lea rdx,[rdi+7]`.
- The bit buffer's nPos must be `unsigned long long` (nBits `long long`): otherwise the compiler merges the
  0x200/0 stores into one movdqu.
- Path A keeps flags and format in locals (format as `unsigned short` from an `unsigned char` cast).
- 0x1407D2F30 takes two arguments (verified prototype); Codex's `nItemFormat = 0` is gone (memset did it);
  MapOldItemIndexToCurrent written out so the out-of-range case only stores -1.
- Tried for the last spot: forceinline, swapped inline parameter order, a local for the id, Read vs ReadSigned
  for the dropped 10 bits, a local for nSpawnType, walk.py twice (280 s each): no change.
