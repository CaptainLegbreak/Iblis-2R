
## 2r-gg31 (claude), 2026-12-12 23:40:25

Same message-post family as 140A30D10/140A30D60/140A30DB0 (released earlier). The original
addresses its 0x58 frame through `mov rax, rsp` and copies the 16-byte payload and the
8-byte header through xmm temporaries; plain struct construction folds the copies away
and builds the message in place in a 0x48 frame. Logic (queue offset, type, flags, id -1,
null second value) is right in candidate.cpp.
