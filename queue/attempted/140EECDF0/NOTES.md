
## 2r-8hy5 (claude), 2026-12-21 00:07:32

# 140EECDF0 Record::GetField (2r-8hy5)
candidate.cpp is the same size (209) and differs only in scheduling at the start: the original stores the two zero
qwords of the result before comparing nField with g_141D38140; ours compares first. Tried ctor init list, ctor body,
NSDMI, local copy of the sentinel, std:c++17. Field type 0x1A check, variant table search (24-byte entries, id at
+0x10), offset >= 0 -> instance data + offset, else defaults[~offset] (64-byte entries).
