
## 2r-7a4c (claude), 2026-12-22 13:42:20Z

# 0x140173490 notes

Opens a panel picked by a stored counter: minimum 2 or 3 by the current mode (byte +0x1B of the 32-byte entry g_0000000141E148C8[g_0000000141EDAEB8]); needs the counter (0x14016E920 on 0x141EF6918, key 0xA3E4B0A1AD824BD4) to reach it and an open host (0x140172100); picks the (counter - minimum)th type-2 entry of the list at 0x141ED9E28 (id, else 0xE8C), stores it in 0x141EDAEAC and then runs the same close/open sequence as 0x1401735E0 with callback 0x140172B80.

Closest try (best.cpp, with a FindId helper returning the default) differs in three spots: the original loads the table pointer before the index and addresses it as [index*32 + table]; it saves rbx at entry+8 and keeps the 8-byte local at entry+0x10 (we swap the two home slots). Same home-slot difference as 0x140435C50.
