
## 2r-l20v (claude), 2026-12-23 13:58:24Z

2r-l20v, 2026-12-23. All 1,711 instructions come out right and every stack place but one shared slot. Closest source: 25 raw differences (shared folder d2r/lane20/140F97FE0/closest-25.cpp).
What gave it:
- 0x1407EED70 with its body in the unit (r9 for the allocation hook after `Apply(Settings)`), and KEEP_PLACE on every settings object that is passed to it (both `With` and its result), or they share places.
- A named value: `IntSettings(const char* szName, int nValue, Entry&& tEntry = Entry())` with KEEP_PLACE(tEntry), so the entry lives as long as the whole expression.
- The two values of "between" are 8-byte objects with an array (int a[2]): objects with arrays are laid after the others.
Left: r15's home (written before AddMember, read after the loop that copies the names) shares the place of the smallest value (1, 1) in the original and of the largest one here;
and the two method values ({function, 0}, one place for both) share with other objects unless one kept local holds them, which loses the second store of the 0.
