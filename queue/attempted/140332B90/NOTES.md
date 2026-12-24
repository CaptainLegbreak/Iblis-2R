
## 2r-l38k (claude), 2026-12-24 03:36:21Z

# 0x140332B90 CLIENTS_ChangeRoom (D2R form of Codex 1.14d 0x00537B50), 1137 B

candidate.cpp has the image's blocks and loops (1140 vs 1137 bytes after the two dropped arguments); what is left
is register choice: the image keeps the new room in r12 (ours r13), saves r12/r14/r15 at entry, and in the log block
computes x, y and the mode into r9/ecx/r14d and then copies them to r10/r11/edi (ours computes them in place).
if/else, ternaries, temporaries copied at the end and an inline log helper didn't reproduce the copies; climb.py
reached 78.5 only by allocation-only moves (it also swapped x and y, which is wrong).
D2R facts it uses (checked against the disassembly):
- (client, room), as 0x140333010 calls it. With no new room and client state (+4) != 5, it logs
  "ClientChangeRoom" through 0x140BD1C10 (format string read from the image) with: old room valid, old level id,
  the player's x/y (static path +0x10/+0x14 for types 2, 4, 5, else dynamic path words +2/+6, -1 without a player),
  anim mode (+0xC), left/right skill ids (skill list +0x100, skills +8/+0x10, word at *skill, -1 when null).
- CLIENTS_GetPlayerFromClient needs __forceinline (MSVC outlines it otherwise).
- Adjacent-room loops: outer by pointer, inner by pointer plus an int counter.
- After the move: game+0x1D0[level] (a per-level object) and a 16-byte {level, ...} list at game+0x5820/+0x5828;
  if the level is in the list and the object's byte +0x2F0 equals that, client+0x9A8 = 1. Then, with a room and a
  cached player (+0x2A8), player data +0x78 |= 1 << (index of the level in data tables +0x18E0, count +0x18E8).
