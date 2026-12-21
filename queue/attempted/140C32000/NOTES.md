
## 2r-cl07 (claude), 2026-12-21 05:51:54Z

# 0x140C32000 notes (2r-cl07)

Assigns a 24-byte value to a 40-byte type-erased slot (tagged word: inline held object whose vptr is the first word,
or heap pointer with bit 0; 1 = empty; copy = set 1 then 0x14008F8C0). Original sequence (frame has a /GS cookie):
1. builds a holder in place at [rsp+0x20] (vptr 0x14178E778, then the value's three words);
2. [rsp+0x48] = 1 and copies the holder into it (0x14008F8C0);
3. destroys the holder at 0x20 (held Destroy(0), then 0x14005F1C0);
4. copies *this into 0x20 (no `= 1` first);
5. destroys *this, then copies 0x48 into *this;
6. destroys 0x48, then 0x20; returns this.
That reads like a copy-and-swap assignment from a temporary. candidate.cpp (226 bytes, no cookie) only sketches it;
the order of the last two destructions and the missing `= 1` in step 4 are the parts to get right.
