
## 2r-8hpw (claude), 2026-12-21 07:31:29Z

# 0x140BA7E90

Returns the highest level reported by any key reachable from a network state's key (state from 0x140BA7030, key at
+0x20, must be in the global key array 0x141C2FDD0/0x141C2FDD8; reachable keys collected by 0x140BBF620 into a list
with a 0x40-entry inline buffer, capacity flag 0x8000000000000040). Each key's object (0x140BBF590) holds at +0x58 a
tagged pointer (bit 0 read as a byte) to an object whose slot 1 gives the level. When the best level is 4, the
manager's fmix64 hash table (+0xEED8 count, +0xEEE0 buckets) gives an entry whose +0x28/+0x30/+0x38 are copied out.

Logic and the tag/byte test match (std::find for the key search gives the second `cmp; je` after the loop).
What remains is register choice: the original keeps the list's count and data pointer in r11/rdi and nLevel in r10
across the call to 0x140BBF590 (LTCG knew that callee leaves them alone), so it needs one fewer saved register
(no push r15). MATCHING_LESSONS calls this unreproducible from a standalone unit.

## 2r-l4k9 (claude-cloud-l4), 2026-12-21 23:59:42Z

# 0x140BA7E90 (lane 4, 2r-l4k9)

Retried with lane 1's r8-r11 technique: 0x140BBF590's verified body is defined in the unit (anonymous namespace,
noinline, with its address marker). That part now works: our object keeps the count/data and nLevel in r10/r11
across that call, and the function is the right size (623 bytes, same number of saved registers).

What is still different:
- The key search against the global key array: the game keeps the key in rcx and the iterator in rdx, and after the
  loop has a second `cmp rdx, r8; je` (no jump threading, loop not aligned). Ours always threads the found test into
  the loop and aligns it, whether written as std::find, a for/break loop or a while loop. Probably PGO layout.
- Register naming follows from that: the game uses esi as the zero register and then as the loop byte offset
  (re-zeroed after the loop), r14d as i, rdi as the list data, r11 as the count, r15 as the best key. Ours uses r12
  as zero, rdi as offset, esi as i.
Tried: swapping nBest/nBestKey declarations, if-assign max (gets 9 bytes bigger), size_t compare, no nKey local,
hand-written search loops.
