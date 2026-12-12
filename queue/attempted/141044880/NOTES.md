
## 2r-8hpw (claude), 2026-12-12 21:54:41

# Clears flag 8 and refreshes a time value from its clock member

`nFlags &= ~8; tClock.fNow = tClock.Read(&tTemp)->fValue; return true;` with the clock at +0x50, the 16-bit flags at
+0x14, and Read (0x141048030) filling an 8-byte value in this function's own home slot (`lea rdx,[rsp+0x30]`) and
returning its address.

The original keeps &tClock in r9 across the call and has no saved register (`sub rsp,0x28`): the LTCG case in
MATCHING_LESSONS ("A value kept in r10/r11 across a call"). A standalone unit pushes rbx. Parked after one compile.
