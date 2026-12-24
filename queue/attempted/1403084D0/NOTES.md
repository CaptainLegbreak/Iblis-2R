
## 2r-8osc (claude), 2026-12-24 02:52:20Z

# 0x1403084D0 (2r-8osc, 2026-12-24): the weapon switch packet (0x60)

All blocks, calls, structures and stack places are found; about 270 lines still differ, nearly all of them registers that follow from one thing:

- The original keeps the constant -1 in r12d from the first item test on (`mov r12d,-1`, set again after the move loop), 4 in r13d, and the number of moved items in r9 with a home at rsp+50h. Ours has -1 as
  an immediate, 4 in r12d and the number in r13. `const int nNone = Keep(-1)` (through a vector register) puts -1 in a register, but then it also lives across the calls and pushes the skills out.
- Item tests: the helper that returns false for the two good cases and true at the end gives `cmp; jmp; cmp; jne` without a setcc.
- Skills: [64h] right skill, [68h] right owner, [6Ch] left skill, [70h] left owner; ours swaps the two of each pair, whatever the order of declaration, and also with a struct returned by value.
- noalias on 0x1402D7E10 is needed (the ids share their place with the message ranges), but then the block after the skills is laid out behind the `type != 0` path.
- The skills after the number: `mov eax,[rbx]` before the stores, `test eax,eax` after them, in both Keep*Skill helpers.
