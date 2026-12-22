
## 2r-8osc (claude), 2026-12-22 20:16:00Z

All instructions agree except the call to 0x1403DB9C0: its arguments 5, 6 and 7 are never stored in the original. None of its 5 call sites stores them and the callee never reads the slots, so the link dropped them; the entry 0x1403DB9C0 args 5,6,7 is not in build/ltcg_dropped_args.json (request in docs/notes/claude.md). With that entry in memory 13 of the score points stay, because the original schedules the word store before the others, as if the dead stores had never been there (same limit as 1404510F0 and 140450C70).
The region loop needs an explicit begin/end pair: `pEnd = pMonData + (int)nMonCount` first, then `for (pData = pMonData; pData != pEnd; ++pData)`. A range-for keeps the pointer in the wrong register.
