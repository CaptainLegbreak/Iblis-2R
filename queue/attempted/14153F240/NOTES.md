
## 2r-9ydx (claude), 2026-12-22 08:40:23Z

# 14153F240: open one of four codec slots (0x2408 bytes each)
Logic certain (candidate.cpp): clamp the version to 4, refuse one already open, then the first slot with a key (+0x14) but no id (+0x10), then any
without an id; id = (++counter byte, skipping 0) << 8 | version. `*pId = ...; pSlot->nId = *pId;` keeps the two tails apart (written with a local id
they are merged). `int n = nVersion < 4 ? nVersion : 4` gives r9d for n. Left: the original keeps the slot in r8 and moves it to rcx for the call; ours
has it in rcx from the loop. Defining 0x14153F730 in the unit (static noinline) and extra arguments do not change that.
