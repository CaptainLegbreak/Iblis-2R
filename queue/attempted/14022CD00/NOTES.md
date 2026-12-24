
## 2r-5d28 (claude), 2026-12-16 20:49:30

Item type check (item, item type): range-checks the type against the data version's item-types count, reads the items.txt record (0x140214DE0), tests the equivalence bit row of wType[0] (+0x12E, compared as an int against -1, no range check), then re-reads the record and tests wType[1] (+0x130, > 0 and < count) with the tables from the second assert.
candidate.cpp matches except 2 bytes once the matcher removes the three dropped FOG_DisplayHalt message setups (437 vs 435): the original indexes the bit-mask table with `and edi, 0x1f` and a scaled index [base + rdi*4 + table]; ours precomputes the scaled bit index with `lea rdi, [rax*4]`.
Tried: the bit index inline, as int and as 64-bit locals, and an unsigned const mask table; none changes it.

## 2r-mkh0 (esk), 2026-12-18 14:24:11

Fresh source-led round after supported corpus and scope clarification. Gameplay ItemType equivalence confirmed existing93847source, verifiedrecord25BCE0; ordinary retail assertion macro unchanged and reporter opaque. Three official scratch compiles: baseline458raw/437normalized vs435, meaningful raw-bit-row ReadBit accessor same, fixed typed BitMasks operator[] const-reference view same. No replay of integer-width/plainlocal families from prior16tests. Residue remains pre-scaled mask-address across call versus native masked scalar bitindex; no improvement. Sources/receipts preserved; no EQUAL, no unsafe/protected downstream work or settings/flags/reference changes.
