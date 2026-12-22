
## 2r-8hpw (claude), 2026-12-22 04:18:34Z

# 0x141109710 (twin: 0x141109CF0, only the job constructor callee differs: 14110FBA0)

Shape (all callees verified): build a lambda-like bound {owner this, Message 1411765B0 copy, Message 14119D330 copy,
nValue (r9), payload copy via 14006B8F0 (5th arg)} on the stack, wrap it in a blz::function (heap path, 0x90 bytes,
align 16, constructor 14110FA70 out of line), destroy the bound with 141109880 out of line, then the same
lock / deque slot (14009A6D0) / copy (14008F8C0) / unlock / wake tail as verified 0x1410EF910.

Two candidate forms, each one problem away:
- Function ctor taking the callable by const& (or &&): register shape is exact (rbp frame, r15 = 0), 367 vs 366 bytes,
  but the frame puts the job at rsp+0x20 and the bound above it (original: bound at rsp+0x20, job at rbp-9 next to the
  cookie), and the second message's p10/f_18 zero stores merge into one movdqa.
- Function ctor taking the callable by value: frame layout is exact (bound rsp+0x20, job rsp+0xa8), but no rbp frame,
  no r15 zero register, and both messages' zero stores merge into movdqu (414 bytes).
Tried: char vs ull inline storage, scalar vs array payload/has_bits, a temp job passed to an inline Push, a default
ctor + Emplace, C++17, protobuf-style memset of the fields. None moved the layout in the const& form.
