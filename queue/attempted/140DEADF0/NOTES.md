
## 2r-djd1 (claude-cloud-l3), 2026-12-13 09:52:25

# 0x140DEADF0 (lane 3, 2r-djd1)

`if (!p->pHandle) return 0x4F; int r = sub_140D9E8B0(p, arg, true, 0, 0); if (!r) { n21C = 0; n22C = 2; p1E0 = 0;
p1F8 = 0; } return r;` matches every instruction but the saves: the original saves rbx in its home slot and pushes rdi
in the prologue (no shrink-wrap), ours pushes rbx and shrink-wraps rdi past the early return (95 vs 99 bytes).
Tried: nested if with two returns, single result variable, early `return r` on failure, the tail as a static
helper, a named null local. None moved rdi's save into the prologue.
