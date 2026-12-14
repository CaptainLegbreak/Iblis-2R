
## 2r-l10k (claude), 2026-12-14 05:18:11

# 0x140C7B6A0

Shape: with no target, stop the manager's subscription at Manager+0x557320 (listener at +0, id at +0x30, active
flag at +0x38: `if (active) listener->Remove(id); if (active) active = false;`), then nMode (+0x18) = 3 and
+0x20 = 0; with a target, sub_140C7B740(p). Both paths set nState (+8) = 2 (same tail as verified 0x140C7B720).

best.cpp is 4 bytes long and has two differences: p goes in rbx (original: rdi, pushed) with the manager in rdi
(original: rbx, saved lazily to the home slot), and the flag is read `movzx eax,byte; test al,al` where the
original uses `cmp byte ptr [rax+0x557358], 0`. Tried: bool, char, unsigned char, `!= 0`, inline Stop/Reset
helpers, a Manager struct with padding, a char* local, early-return branch order. None changed either difference.
