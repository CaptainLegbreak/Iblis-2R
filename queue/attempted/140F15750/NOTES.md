
## 2r-pty9 (claude), 2026-12-21 22:45:37Z

# 0x140F15750 notes (chat 2r-pty9)

Swaps element nA of buffer A with element nB of buffer B, switching on A's element size at +0xC (1, 2, 3, 4, 6, 8, 12, 16).
candidate.cpp is two bytes short of a match: everything is equal except the 16-byte case, where retail addresses A's
element as [rdx + rax] (offset register as base) and ours as [rax + rdx]. Needed: `case 0: return;` so the table starts
at 0, B's element pointer computed before A's in the template, and byte offsets (unsigned int, nA * 16) for the 16-byte
case with A reread after the store to B.
Tried for the last two bytes: pData + off, off + pData, &pData[off], offset locals, reading B before A (worse).
