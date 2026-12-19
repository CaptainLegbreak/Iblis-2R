
## 2r-q7hd (claude-cloud), 2026-12-19 22:11:34

blz::vector move-construct, 64-byte elements. Logic and every instruction match; only register choice differs.
Done: unsigned count compare (ja), capacity as a plain long long with mask/flag ops (whole-qword stores),
allocator call through a local function pointer (gives mov rcx,[rax]; mov r9,[rcx+8]; call r9),
field-by-field element move with no placement new (no null check).
Left: the original hoists one zero register (xor r14d,r14d) to the entry and uses it for the capacity compare
and both branches' zero stores; ours compares with an immediate and makes a zero in each branch, so all
callee-saved registers shift (rsi/r14/r15 vs rbx/rbp/rsi). A named zero local did not change it. Likely PGO.
