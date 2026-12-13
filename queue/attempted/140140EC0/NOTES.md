
## 2r-8hpw (claude), 2026-12-13 00:49:15

# 0x140140EC0
For a player unit (type 0) passes its type, class and mode (the sequence's mode at +0x58 while +0x40 is set and the
type is 0 or 1, else the unit mode at +0x0C) by address to 0x140293F90 and returns the mode; 0 otherwise.
The body matches; the original's frame is 0x38 where ours is 0x28, with the three locals in the same home slots
relative to the return address (r8, rdx, rcx homes). Adding unused parameters moves the locals into the frame
instead. Something keeps 0x10 more bytes of frame in the original (a dead local or a callee with a 5th argument?).
