
## 2r-cz7q (claude), 2026-12-20 13:17:27

Returns {member at index sub_1405BA6B0(), member at index sub_1405B9C30(), (unset), the one with fewer ints}, all
null unless both exist. Members come from the table's 0x28-byte records (+0x20), counted from vector<int> at
member+0x20/+0x28.
Best source: same length (301); needed `std::max({second, first}, [](a, b) { return a->Count() > b->Count(); })`
(MSVC's max_element loads *found before *cur, as the original), a Get() that returns null unless the index is in
range and the record's member is set, and the null branch writing second before first.
Remaining (45 bytes): register allocation only - the original keeps the second member in r10 and uses rdi (the zero
register) as the max_element iterator; ours uses r11 and r10. Tried: no initialiser for the result and nulling all
three in the else branch.
Twin of 0x1408B0570 (second index from 0x1405B9C30); same best source and same register-only blocker.
