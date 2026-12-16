
## 2r-n6k7 (claude), 2026-12-16 12:36:30

# 0x0000000140318AF0 — 8-byte register-only diff at +0x47..+0x73 (rdx/eax vs rcx/rax/ecx)

- Function checks `pSkill`, `pSkillsTxt`, `wItemType > 0` (`+0x38`), inlined `ITEMS_CheckType(UNITS_GetDataSet(pUnit), nItemType, 0x30)` (`D2DataTablesStrc` `+0x1370` `nItemTypesTxtRecordCount`, `+0x1380` `nItemTypesIndexStride`, `+0x1388` `pItemTypesEquivTable`, masked `int` return for `and edx, 0x10000`), `pSkillsTxt->nField34 == 2` (`+0x34`), and `sub_0000000140291B00(pUnit, pSkill)`.
- With `short wItemType = pSkillsTxt->wItemType; if (wItemType <= 0) return 0; int nItemType = wItemType;`, `UNITS_GetDataSet(Unit*)` using `if (!pUnit) return 0; return pUnit->tableIndex;`, and `DATATBLS_CheckItemTypeEquiv` returning masked `int`, the compiled function is **exact size (201 B after LTCG)** and matches every instruction and register at `+0x00..+0x46` and `+0x74..+0xc8`.
- **Remaining diff (8 bytes in `+0x47..+0x73`):**
  - Original: `lea rdx, [g_141E14C40]; add rax, rax; mov rdx, [rdx+rax*8]; mov eax, [rdx+0x1370]; cmp r9d, eax; jge; cmp eax, 0x30; jle; imul r9d, [rdx+0x1380]; mov rax, [rdx+0x1388]`
  - Ours: `lea rcx, [g_141E14C40]; add rax, rax; mov rax, [rcx+rax*8]; mov ecx, [rax+0x1370]; cmp r9d, ecx; jge; cmp ecx, 0x30; jle; imul r9d, [rax+0x1380]; mov rax, [rax+0x1388]`
- **Tried:** C++14 and C++17, `static`/`inline`/`__forceinline` helpers, `ITEMS_TypeEquivalenceLUT` + `ITEMS_CheckTypeEquivalenceFromLUT` Codex helpers, `D2DataTablesStrc&` reference return, `gdwBitMasks[32]`, `int*` vs `unsigned int*` LUT, reordered helper parameters `(nType1, nType2, nVersion)` and `(Unit*, nType1, nType2)`, nested `if`s vs early returns, `int` return from `UNITS_GetDataSet`, member function `CheckItemTypeEquiv`. None moved the `+0x47` register pick from `rcx` to `rdx` (likely LTCG cross-TU inlining artifact from `Items.cpp` `ITEMS_CheckType`).
