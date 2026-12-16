# 0x1403E1A30

Checks whether flag nIndex (0 to 15) applies to a unit. The 12-byte entries at 0x141733660 decide: the first int set means always (returns 1), the second set or the third clear means never (returns 0), otherwise the bit is read from the unit's MonStats-style record from 0x14006CB50 (tableIndex at unit+0x1BD, class id at +4), as byte `+0x104 + (nIndex >> 3)` masked with g_14165ABB0[nIndex & 7]. Taking a pointer to the entry once gives the shared `lea rdx,[...]` base, and matched straight from the plain early-return form.
