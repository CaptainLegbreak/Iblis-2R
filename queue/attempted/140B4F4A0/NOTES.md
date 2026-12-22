
## 2r-8hy5 (claude), 2026-12-22 10:51:36Z

# 140B4F4A0 (2r-8hy5)
TACT build-config: parse a manifest entry's C-Size (+0x10) and E-Size (+0x24) from *ppCursor..pEnd: skip spaces (' ' or 9..13),
sub_140BCED40(cursor, end - cursor, &value, &error), on success *pp += n; failure logs sub_140BD1C10("tact", 4, "<>", 0, msg, key) and
returns false. Args: (key, ppCursor, pEnd, sizes).
Best (284 vs 280): one __forceinline helper whose skip loop is `for (const char* p = *pp; p < end && IsSpace(*p);) *pp = ++p;` with
`*pp += n` - that gives the original's `add [rbx],rax; mov rcx,[rbx]` and its rbx/rdi roles. Left: the original's FIRST skip loop has the
other shape (`inc rax; mov [rdx],rax; mov rcx,rax`, char in r8b, falls straight into `cmp rcx,rdi`) and puts both log calls at the end;
ours uses the same shape for both loops and places the C-Size log block after the first loop. Tried: early returns, a shared
message variable, nested success, and a different skip helper per field (worse, 293).
