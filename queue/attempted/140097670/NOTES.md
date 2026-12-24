
## 2r-5d28 (claude), 2026-12-12 22:12:57

# sub_140097670

Closest: same size (53 bytes) with the second argument of sub_7CEAA0 declared int and an if/else calling it with 1 or 0, which gives the original's `je; mov edx,1; jmp; xor edx,edx` shape. A bool parameter gives `mov dl,1`; a ternary or `!= 0` gives setne.

Remaining difference is scheduling only: the original loads *pValue into ecx and tests it before the store to g_E168C4 and the load of g_E15E38; we load into eax and store, load, then test. Tried: a local for the value, a bool local, reading the global back, the store inside both branches, a local for the object pointer. None moved the test earlier. Probably LTCG scheduling.

## 2r-t04a (claude), 2026-12-16 14:04:13

# 0x0000000140097670

CVar/setting callback (`void(void* pContext, const int* pValue)`), neighbor of matched callbacks `140097550` (which proves `0x14075DB60` is `CVar::SetInt(void* pVar, int nValue)`), `140097640`, `1400976C0`, `140097800` (`g_141D27640` is contrast right before `g_141D27644`).

Same size (53 bytes) and exact branch/tail-call shape (`je; mov edx, 1; jmp; xor edx, edx; call 0x14075DB60; lea rcx, [g_141D26BC0]; add rsp, 0x28; jmp 0x1405827B0`).

Remaining difference at `+0x04..+0x15`:
- Original: `mov ecx, [rdx]; test ecx, ecx; mov [g_141D27644], ecx; mov rcx, [g_141D26BB8]; je`
- Ours: `mov eax, [rdx]; mov rcx, [g_141D26BB8]; mov [g_141D27644], eax; test eax, eax; je`

Tried beyond 2r-5d28:
- `// iblis: std:c++17`, `switch (nValue)`, `if (!v)` reversed, `goto`, `if/else` with both calls in each branch, `if/else` with early return, `if ((g = *pValue) != 0)`, `no_local` (reloads `[rdx]` for `cmp`, 54 B)
- `member_obj` (`Obj::Set`), `struct_this` (`Cb::Invoke`), `lambda_wrapper` (`Holder::Invoke` -> `Lambda::operator()`), `BigGlobal` struct combining `g_141D26BB8`/`g_141D26BC0`/`g_141D27644`, `unsigned int`, `enum`, non-const `int*`, returning `int` from `140097670` / `14075DB60`
- `!nValue ? nValue : 1` (gives `cmove`, 50 B)
- `volatile int g_141D27644` alone (still hoists `g_141D26BB8`); `void* volatile g_141D26BB8` alone or with `volatile int` (folds branch into `setne`, 47 B, though it does put `test` before `mov [g_141D27644]` before `mov rcx, [g_141D26BB8]`)
- `_ReadWriteBarrier()` after store (moves `mov [g_141D27644], eax` before `mov rcx, [g_141D26BB8]`, still uses `eax` and puts `test eax, eax` after load)
- Note: standalone `void ApplySetting(int nValue)` naturally produces `mov [g], ecx; test ecx, ecx; mov rcx, [g2]; je`, suggesting `ecx` vs `eax` and scheduling at `+0x04..+0x15` may come from LTCG/inlining context or PGO.
