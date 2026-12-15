
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 18:46:36

# 0x1404B89A0

The original keeps nY (r9d) in r11 across the call to 0x1404B8710, which means the compiler knew that callee leaves r11 alone. Per the lessons (r10/r11 across a call) a standalone unit can't reproduce this, so I'm parking it. candidate.cpp has the body: the args are (game, target, x, y, unused, mode byte, unused, flag byte), then 0x1404B8710(target, 0, flag, 0), then 0x14042CC10(game, target, x, y, mode, 0, (short)4), and on success 0x1404B87C0(game, target) and true. Without IPRA it needs a third saved register (rbp).
