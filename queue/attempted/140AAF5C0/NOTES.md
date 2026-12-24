
## 2r-l13k (claude-lane13), 2026-12-22 08:28:27Z

Tell() of a stream handle: 0x140AA2050 returns the referenced stream through a hidden pointer ([rsp+0x30]); two guards follow (the SRW lock
at +0x10, then the reference, dropped by 0x140AA3E40).
The image reads the returned pointer once from [rsp+0x30] into rbx, never reloads or stores it, and jumps straight to a bare `return -1`
when it is null: LTCG knew that 0x140AA2050 does not keep the hidden pointer. Without that knowledge ours either reloads it after every
call (guards on the returned object itself, c1..c4) or stores copies for the unwind funclets (b, e4).
Next: match 0x140AA2050 (211 bytes, open), then copy its verified body into this unit with internal linkage (the register technique).
140AAF6C0 is the same function over the size field; 140AA5E00 140AA5FB0 140AA6470 140AA70E0 140AA78D0 140AA7E10 call 0x140AA2050 too.
