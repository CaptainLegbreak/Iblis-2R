
## 2r-7a4c (claude), 2026-12-21 03:22:35Z

# 140B1B630: chained hash set emplace (64-bit key, fmix64 hash)

Shape is clear: rehash if no buckets (sub_140A1E3E0(map, count)), find via predecessor link, return
{node, bucket, buckets+count, false} when found; else allocate a 0x10 node (BB4BD0 Allocate(0x10,0x10)),
link it, ++size, call the load-factor check 140A1E360 and recompute the bucket if it rehashed, return {.., true}.

Best is within a few bytes (371/373). Open differences:
- the original keeps two copies of the bucket pointer (`mov r10, r9` after each load of [rcx+8]): r10 indexes,
  r9 builds the end pointer. Ours has one. Tried a local reloaded after the first rehash, a count local, and an
  inline Set() helper that reads map->ppBuckets + count; none gives the copy.
- original reads the bucket count once in phase 1 (r11) and, after the load-factor call, loads ppBuckets (r8)
  before `test al,al` and the count separately in each branch; the result stores are duplicated per return.
- callee-saved choice: original r15 for the bucket, r14 for the new node (saved at [rsp+0x50]).
