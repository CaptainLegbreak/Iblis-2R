
## 2r-cl07 (claude), 2026-12-21 05:52:52Z

# 0x141048550 notes (2r-cl07)

Looked at only briefly on Dec 21 and handed back unattempted to keep the queue moving.
Copies pixel rows between two formats: equal formats copy rows*bytes-per-pixel at once (memcpy tail call), otherwise
per-pixel byte copies; the bytes-per-pixel come from two 32-entry tables chosen by bit 7 of the format.
