
## 2r-6yyw (claude), 2026-12-22 12:43:04Z

# 0x141108920 Sender::Post (queue a job holding three messages and a payload)

Best candidate: candidate.cpp. Same size as the original (397 bytes); 21 bytes differ, all of them frame offsets.

The code matches instruction for instruction: the captures (sender, copies of the 0x1411765B0, 0x14119D330 and
0x1411765B0 messages, the payload moved by 0x14006B8F0) are built on the stack, a type-erased function is built in
place (tag 1, allocator slot 1 for 0xB0 bytes, tag = pointer | 1 when it is not the inline slot, ctor 0x14110F7C0),
the captures are destroyed by 0x141108AB0, and the job goes onto the queue at sender+8 under its SRW lock
(0x14009A6D0 slot, 0x14008F8C0 move), then the condition variable is woken and the function destroyed.

What is left is the frame. The original puts the captures at rsp+0x20..0xC8, the function at rsp+0xC8 (8-aligned)
and the cookie at rsp+0xF0. Ours puts the function at rsp+0xD0 and the cookie at rsp+0xF8: with an integer array in
the function, /GS makes it the protected buffer and aligns it to 16.
- Tried: an array of 1, 4 or 0x20 bytes in the function (always 16-aligned); no array (no cookie at all, 381 bytes);
  has_bits as an array so the captures are the buffer (the captures go to the top, 400 bytes); declaring the
  function before the captures; the captures as a temporary with a destructor.
- Needed: something that keeps the cookie and the function next to it, without 16-aligning the function.
