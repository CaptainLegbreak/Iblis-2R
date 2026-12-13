
## 2r-s48u (claude-cloud-l2), 2026-12-13 10:50:31

# 0x140D7F1E0 notes (lane 2r-s48u)

candidate.cpp matches the null check and the registry-list search exactly (inline IsRegistered helper with a
do-while that tests the target before advancing; `return 0x24` lands right after the loop).
Remaining difference is only block layout of the range checks: the original puts the `mov eax,0x25; ret` block
straight after the first check (`comiss 0,a; jbe next`) and the later checks jump back to it; ours puts it at the
end (`ja`). Tried: one || chain, separate ifs, `0.0f > x` operand order, positive && form (changes comiss
operand order), result variable with nested ifs (0x25 hoisted into eax before the checks, 101 B).
