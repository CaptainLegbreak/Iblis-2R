
## 2r-6yyw (claude), 2026-12-22 18:28:28Z

# 0x1402A38D0 (2r-6yyw)

Looks up a 0x20-byte entry by key in the range table g_0000000141EDBA50 (start/end
indices into the array at g_0000000141E15400), matching sub id, kind (0xff = any)
and a level window (min 0xff = any), then returns values[Limited(count)] using the
global seed pair g_0000000141D70678 / g_0000000141D7067C.

candidate.cpp is the same size as the original (400 bytes, with the D2_ASSERT
message argument removed as a dropped argument) and 18 bytes differ, all in the
found block: the original builds the entry pointer in r9 (`add r9, rax`, on top of
the array base) and keeps count/index in r8d; ours puts the pointer in r8 and the
count in r9d. Everything else is identical.

Tried without effect: entry pointer from a local, from the loop pointer, through
an inline Pick(Entry*) helper, index into the global twice, count in a local,
Limited returning int/unsigned or assigning in place, const int& parameter
(that one reloads count from memory), range copy or reversed start/end loads,
and a break with the pick after the loop (worse).
