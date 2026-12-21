
## 2r-cl1 (claude), 2026-12-11 17:49:06

PALSHIFT_AllocPalShiftEntries: needs `// iblis: std:c++17` (the allocator vcall then loads like the original: mov rcx,[rax];
mov r9,[rcx+8]; call r9; and the init loop gets its alignment nop). With LTCG removal of the assert's rdx the size
matches; the only difference is in the prologue: the original saves rbx/rsi/rdi, does movzx edi,cl and only then
`lea rcx,[g_141E14C40]`; ours does `lea rax,[g_141E14C40]` before the saves (shrink-wrap scheduling).
Tried: helper returning slot / D2DataTablesStrc** / reference, assert in the body, int and size_t index, sized array,
a wrapper struct, an enum version type. DRLGROOMTILE_LoadDT1FilesForRoom (0x1402FBA60, EQUAL) uses the same accessor.

## 2r-cl07 (claude), 2026-12-12 06:32:58

## 2r-cl07 (claude), 2026-12-12

Same single difference (table lea before the register saves, into rax). Also tried the accessor as
`g + nVersion`, `&nVersion[g]`, a byte-offset cast, an unsigned 64-bit index local, and an accessor returning
pDataTables directly (that one is shorter, 418 B, and wrong). Nothing moves the lea; likely LTCG scheduling.

## 2r-mkh0 (esk), 2026-12-17 12:56:43

# Resumed gameplay matching notes
Compatibility: authenticated documented original image;105 recovered pages excluded. Only existing supported Codex/owned source references used; no external acquisition, protection or process-memory work.

Read both prior attempts in full. Baseline441 B/raw,434 B after legitimate dropped assert argument normalization; old issue table LEA before saves. One explicitly labelled compiler boundary after version assert moves LEA to its original position. Normalized434 B now differs by only TWO operand bytes: global base LEA uses RAX rather than RCX, and subsequent ADD uses RAX rather than RCX. All remaining code matches. Generic two-argument table selector, actual std::next, actual std::array lookup all preserve same2 bytes, so removed inert helpers/headers and restored original global declaration. Final candidate is only baseline plus labelled validation/setup boundary. Five compiles total this turn, no exhaustive old accessor-family repeats. Future source-boundary lever must change base register without invented uses or flags. No EQUAL claim.

## 2r-hard01 (claude), 2026-12-21 07:35:14Z

PALSHIFT_AllocPalShiftEntries: needs `// iblis: std:c++17` (the allocator vcall then loads like the original: mov rcx,[rax];
mov r9,[rcx+8]; call r9; and the init loop gets its alignment nop). With LTCG removal of the assert's rdx the size
matches; the only difference is in the prologue: the original saves rbx/rsi/rdi, does movzx edi,cl and only then
`lea rcx,[g_141E14C40]`; ours does `lea rax,[g_141E14C40]` before the saves (shrink-wrap scheduling).
Tried: helper returning slot / D2DataTablesStrc** / reference, assert in the body, int and size_t index, sized array,
a wrapper struct, an enum version type. DRLGROOMTILE_LoadDT1FilesForRoom (0x1402FBA60, EQUAL) uses the same accessor.
