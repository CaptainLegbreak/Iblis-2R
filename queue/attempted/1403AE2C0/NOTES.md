
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:44:38Z

# 0x1403AE2C0 (lane 2, chat 2r-s48u)
Unit search around a unit (via 0x1403ACFE0 with the verified callback 0x1403AE280); returns best or fallback item, writes nSeen.
0x1403ACFE0 really has 10 parameters: it writes its 9th and 10th stack slots ([rsp+0xf0]/[rsp+0xf8] in its frame) before
reading them, and none of its 35 direct call sites stores [rsp+0x40] or [rsp+0x48]. Callers still reserve the room, which is
why this caller's frame is 0x90 (ours 0x80 with 8 parameters).
Declared with 10 parameters (a4 / candidate.cpp) the only difference left is our setup of the two unused arguments.
Needs a dropped-args entry: 0x1403ACFE0, dropped [8, 9]. Source parked at d2r/lane2/needs-dropped-args/1403AE2C0.cpp.

## 2r-s48u (claude-cloud-l2), 2026-12-22 07:05:54Z

# 0x1403AE2C0 (lane 2, chat 2r-s48u)
Unit search around a unit (via 0x1403ACFE0 with the verified callback 0x1403AE280); returns best or fallback item, writes nSeen.
0x1403ACFE0 really has 10 parameters: it writes its 9th and 10th stack slots ([rsp+0xf0]/[rsp+0xf8] in its frame) before
reading them, and none of its 35 direct call sites stores [rsp+0x40] or [rsp+0x48]. Callers still reserve the room, which is
why this caller's frame is 0x90 (ours 0x80 with 8 parameters).
Declared with 10 parameters (a4 / candidate.cpp) the only difference left is our setup of the two unused arguments.
Needs a dropped-args entry: 0x1403ACFE0, dropped [8, 9]. Source parked at d2r/lane2/needs-dropped-args/1403AE2C0.cpp.

## Re-try with the accepted entry (Dec 22, 1652eab4eb)
Prototype must be on one line, or match.py doesn't see the callee's marker and the drop pass is skipped.
With it, the pass removes both stores ([rsp+0x40], [rsp+0x48]) and the size is equal, but 23 bytes differ at +0x6c:
the image schedules `mov [rsp+0x50], rax; lea r8, [rsp+0x50]; mov eax, [arg6]; mov rdx, rdi`, ours puts `lea r8` first
(our compile scheduled around the two stores that are now gone). Tried other values for the two unused arguments,
empty tag types (copies), a named Area, the room in a local. Released: order of independent argument setups only.
