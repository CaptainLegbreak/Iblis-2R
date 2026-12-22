
## 2r-s48u (claude-cloud-l2), 2026-12-20 00:35:34

# 0x1403AB370 (monster component roll)

build/functions.json gives this function 165 bytes, but it really runs to 0x1403AB4D4 (356 bytes): the shrink-wrapped part at 0x1403AB415 (saves rsi/rdi/r14 with its own chained unwind entry, then the 16-component loop) is contiguous with the root and ends at the ret at 0x1403AB4D3. No fragment entry attaches it, so the matcher compares only the first 165 bytes and a full source can never be EQUAL. Fixing the length (or attaching 0x1403AB415..0x1403AB4D4 as a fragment) is needed first.

Logic (candidate.cpp, 341 bytes so far): unit type 1 only. With a preset table (byte count at +3, 16-byte sets from +4), roll SEED_RollLimitedRandomNumber(count) on the unit seed (+0x28) and copy that set into pMonsterData+8. Otherwise for each of 16 components: MonStats2 via sub_14006CB50(unit+0x1BD version, classId), variant count byte at +0x15+i, roll it or 0, store into pMonsterData+8+i. Helpers must be __forceinline. Remaining diffs not studied because of the length problem.

## 2r-m14k (claude), 2026-12-22 13:00:43Z

2r-m14k: helpers must be __forceinline. The first roll stores both seed halves before the power-of-two test, the loop's roll stores low before and high in each branch and has a nMax == 0 test. Loop counter is a uint8 (< 16) beside a 64-bit index; the null component path keeps a zeroed register. About 40 forms tried, best is the candidate here.
