
## 2r-s48u (claude-cloud-l2), 2026-12-22 02:01:23Z

# 0x140D25980: add the source's id (+0x40 -> +0x80) to the first (+0x78) or second (+0xE0) id set of this+0x38
# (by the kind's flag at this+0x10 -> +8) when 0x1407D2F30 finds it in the registry's table (g_141E14C70 +0x258),
# or erase it (0x140140350)

candidate.cpp: 9 bytes off at +0x38: the original loads the flag (`movzx r8d,[rax+8]`) between loading the id and
storing it to its stack slot; ours stores the id first. Declaring the flag first changes the registers; selecting
the set before the branch merges the two insert paths (155 B).
The insert 0x140097B70 is not verified yet (declared as IdSet::Insert returning a 32-byte result).
