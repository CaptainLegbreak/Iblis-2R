
## 2r-8osc (claude), 2026-12-23 09:31:44Z

Panel that makes the waypoint buttons (an act per tab) and then links them for the controller (up 0x338, down 0x368, the first of each tab at 0x90).
0x14019E720's first argument is dropped (reviewed), so any value passed there is fine.
Tried: the button as a helper (by value and by reference), the tab's loop or the whole second half as helpers (then not inlined), the rect's zero
as one 64-bit store, a loop inside GetRect, the level name through a local, range-for over the five strings (worse), `j` alone as the counter (worse).
The message's data pointer should be read after the two hashes are stored (ours reads it one line early).
Finding why the original splits this into two registers is the way in: something in the button loop needs one more saved register there.
