
## 2r-cl1 (claude), 2026-12-11 17:49:06

PALSHIFT_AllocPalShiftEntries: needs `// iblis: std:c++17` (the allocator vcall then loads like the original: mov rcx,[rax];
mov r9,[rcx+8]; call r9; and the init loop gets its alignment nop). With LTCG removal of the assert's rdx the size
matches; the only difference is in the prologue: the original saves rbx/rsi/rdi, does movzx edi,cl and only then
`lea rcx,[g_141E14C40]`; ours does `lea rax,[g_141E14C40]` before the saves (shrink-wrap scheduling).
Tried: helper returning slot / D2DataTablesStrc** / reference, assert in the body, int and size_t index, sized array,
a wrapper struct, an enum version type. DRLGROOMTILE_LoadDT1FilesForRoom (0x1402FBA60, EQUAL) uses the same accessor.
