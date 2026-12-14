
## 2r-8hy5 (claude), 2026-12-14 01:22:41

# 0x141501040 (interval timer check)

Logic is settled and the instruction stream matches: elapsed = *pNow - +0x20;
if the virtual at slot 2 says active, compare against +0x10 seconds * 1e6 and
clear +0x18 on success, else against +0x0C seconds * 1e6; on success store
*pNow at +0x20 and return true.

Only difference: rbx and rdi are swapped (original keeps elapsed in rbx and
`this` in rdi; ours the reverse). Tried: a bool local for the virtual call, a
second `this` alias, a combined-seconds form, success-branch returns, split
subtraction. Looks like an allocator tie.
