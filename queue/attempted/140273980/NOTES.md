
## 2r-5d28 (claude), 2026-12-16 20:49:30

Item type check (item, item type): range-checks the type against the data version's item-types count, reads the items.txt record (0x14025BCE0), tests the equivalence bit row of wType[0] (+0x12E, compared as an int against -1, no range check), then re-reads the record and tests wType[1] (+0x130, > 0 and < count) with the tables from the second assert.
candidate.cpp matches except 2 bytes once the matcher removes the three dropped FOG_DisplayHalt message setups (437 vs 435): the original indexes the bit-mask table with `and edi, 0x1f` and a scaled index [base + rdi*4 + table]; ours precomputes the scaled bit index with `lea rdi, [rax*4]`.
Tried: the bit index inline, as int and as 64-bit locals, and an unsigned const mask table; none changes it.
