
## 2r-uct3 (claude), 2026-12-13 00:14:01

Returns the height (dword +0xC) of a 16-byte rect: from pLayout->GetRect() (0x140667940, member returning the rect by hidden pointer) when the byte at +0x52 is set, else from the rect stored at +0x70. The original copies only the size half (two dword moves) in the first branch and the whole rect in the second, then reads the height with a qword load and shr 32.
Plain POD Rect and Size give that shape but add a /GS cookie (81 bytes); giving Size a constructor or member-wise assignment removes the cookie but folds everything to direct loads (40 to 60 bytes). Tried if/else, ternary, size-only copy, whole-rect copy.
