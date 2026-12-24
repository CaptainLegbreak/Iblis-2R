
## 2r-lanes0406-esk (esk), 2026-12-18 19:10:53

Identity: anchored srvhit19 FingerMageSpider, complete primary MissMode.cpp1828 and verified93847unpaired45EA30. Whole target-state aura duration/min5, absolute timeout, allocation/merge, original null lookup-list usage, gfx/expiry/event and return3 corroborated. Direct protected none; ordinary actual StatsEx1592 inline expiry and full8formal Event retained.
Two scratch probes, both606 normalized/native617: full actual source with real id/type accessors; non-original natural grouping of the existing allocation/publication phase into CreateAuraList was inert. Known previousHit16 owner-lifetime/register family remains: native owner stack70/R10, recordR14 and timeoutEBX; source keeps owner in a nonvolatile and changes level/skill/record roles. Not missing source identity or invented clobber. No extra storage/qualifiers/flags tried. Full source/hash/receipts retained; no exact claim.

## 2r-l39k (claude), 2026-12-24 03:04:36Z

2r-l39k, 2026-12-24. Everything is right but one register: the state (record +0xA2) sits in eax in ours and in r8d in the original, so the table base takes rcx for rax (5 instructions, all between
+0xC1 and +0x100). The rest, spills included, came from the early-return missile getters (see "Missile getters and the server missile helpers" in the lessons).
Tried without any effect on it (about 2,000 compiles with contrib/vary.py): the state check as one condition, three ifs, a helper taking a short, int or reference, a helper for the state count, a local state (int, short, reference);
the owner lookup in three forms; the eval call through a helper or direct; the length and the expiry in one or two locals; std::max; the assert written three ways; C++17.
UNITS_GetUnitType/UNITS_GetUnitId(pOwner) in the AllocState call, which made its sibling 0x1403FB110 equal, make this one worse (22 instructions): here the fields are read directly.
