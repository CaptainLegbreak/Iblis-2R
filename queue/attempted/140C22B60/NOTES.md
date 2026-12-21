
## 2r-8hpw (claude), 2026-12-21 07:31:29Z

# 0x140C22B60

Returns the highest level reported by any key reachable from a network state's key (state from 0x140C21D00, key at
+0x20, must be in the global key array 0x141D1EFA0/0x141D1EFA8; reachable keys collected by 0x140C3A650 into a list
with a 0x40-entry inline buffer, capacity flag 0x8000000000000040). Each key's object (0x140C3A5C0) holds at +0x58 a
tagged pointer (bit 0 read as a byte) to an object whose slot 1 gives the level. When the best level is 4, the
manager's fmix64 hash table (+0xEED8 count, +0xEEE0 buckets) gives an entry whose +0x28/+0x30/+0x38 are copied out.

Logic and the tag/byte test match (std::find for the key search gives the second `cmp; je` after the loop).
What remains is register choice: the original keeps the list's count and data pointer in r11/rdi and nLevel in r10
across the call to 0x140C3A5C0 (LTCG knew that callee leaves them alone), so it needs one fewer saved register
(no push r15). MATCHING_LESSONS calls this unreproducible from a standalone unit.
