
## 2r-cl07 (claude), 2026-12-22 07:43:03Z

# 0x1405FD570 notes (2r-cl07, Dec 22)

Reads "layersToHide" and "layersToShow" from a RapidJSON object (through JsonObject** at rdx) into two dwords at rcx+0 and rcx+4. Each read finds the member with sub_140069470 and compares it with the 48-bit-pointer end (members & 0xFFFFFFFFFFFF + size * 32). It stores the value's 32-bit number when the flags' bit 6 (byte +0x1E of the member) is set, and leaves the old value otherwise.

candidate.cpp has the same flow; three things are left:
- The out-iterator lives in the caller's rcx home slot in the original ([rsp+0x30], so rbx is saved at [rsp+0x10]); ours puts it in the rdx home slot. A temporary with an empty constructor passed by address did not move it. See the MATCHING_LESSONS note on by-reference temporaries (0x1405DA1C0) for the next try: a `const T&` parameter.
- The flag test is `movzx; shr cl,6; test cl,1` in the original; ours folds to `test byte,0x40` (also with a bitfield).
- *ppObject is reloaded once more in the original's first block.
