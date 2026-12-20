
## 2r-l7c7 (claude-cloud7), 2026-12-20 02:58:06

# 0x1407C5B00: lowest handler level (at most 3) over the global table at 0x141D0B238

Candidate (250 vs 234 bytes) has every instruction of the original in order: chained-table iteration with a
node iterator (bucket skip as `if (!pNode) for (++ppBucket; ppBucket < ppEnd; ++ppBucket) { pNode = *ppBucket;
if (pNode) break; }`), the tagged holder at +0x150 written as an if/else return (low bit set: pointer & ~1, else
the holder itself), skip when the handler is null, then nLevel = nLevel < v ? nLevel : v from vtable slot 1.

Left: loop alignment and one jump target. Ours pads the begin() bucket-skip loop head to 16 bytes and uses
longer padding before the body loop; retail leaves the skip loop unaligned (likely a PGO cold-loop decision) and
its jae out of that loop goes to the `test rdi,rdi` after it rather than straight to the exit.
