
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:44:38Z

# 0x1403AE2C0 (lane 2, chat 2r-s48u)
Unit search around a unit (via 0x1403ACFE0 with the verified callback 0x1403AE280); returns best or fallback item, writes nSeen.
0x1403ACFE0 really has 10 parameters: it writes its 9th and 10th stack slots ([rsp+0xf0]/[rsp+0xf8] in its frame) before
reading them, and none of its 35 direct call sites stores [rsp+0x40] or [rsp+0x48]. Callers still reserve the room, which is
why this caller's frame is 0x90 (ours 0x80 with 8 parameters).
Declared with 10 parameters (a4 / candidate.cpp) the only difference left is our setup of the two unused arguments.
Needs a dropped-args entry: 0x1403ACFE0, dropped [8, 9]. Source parked at d2r/lane2/needs-dropped-args/1403AE2C0.cpp.
