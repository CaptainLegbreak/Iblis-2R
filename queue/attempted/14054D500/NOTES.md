
## 2r-7iaq (claude), 2026-12-16 20:29:00

# 0x14054D500

The D2R 93847 pair for this function (build/d2r93847.json: 0x... by anchored order, medium) is wrong: the 93847
source is an entt sparse_set::index (asserting lookup), while this function calls the table getter 0x140580D80 and
returns pRecords(+0x38)[entry] (stride 0xD0) or null. Ignore refs/d2r93847/14054D500.cpp; the earlier attempt's
notes (ATTEMPTS.md, the checked handle lookup family) are the right starting point.
