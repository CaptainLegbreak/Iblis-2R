
## 2r-cl07 (claude), 2026-12-22 11:21:06Z

# 0x14038B7A0

Finds the first node of type 0x21 in the level list at level+0x21D8 (next at +0x310), stores the context unit id (or -1) at +0x13C and, unless the node is blocked (+0xA8) or already spawned (+0xB3), spawns through 0x14036BC40(level, x, y, room, -, 0x202). It records the spawned id at +0xBC, sets +0xB3, and hands the pending object at +0x130 to the spawned unit data (+0x78), clearing +0x130 and setting +0x139.

Remaining differences:
- 0x14036BC40 never reads its fifth argument (stack arg at rbp+0xB0; only rbp+0xB8, the sixth, is read at 0x14036BD53), so LTCG dropped it and the call at 0x14038B823 leaves [rsp+0x20] unset. It is not in build/ltcg_dropped_args.json yet. Proposed entry: 0x14036BC40 arg 4.
- Register choice: the original keeps the unit id and the spawned pointer in rax where ours uses rdx/rcx. Tried inline helpers for both, a constant fifth argument and several loop shapes; the do/while with goto gave the right block order.
