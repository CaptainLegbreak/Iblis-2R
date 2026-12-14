
## 2r-8hy5 (claude), 2026-12-14 05:51:22

# 140666500

Linear scan of a hash set (buckets +0x30, count +0x28, node key +0x30, value +8) with an inlined begin/++ iterator; candidate.cpp matches everything except that the original keeps the iterator's 'if (pNode)' test before following pNext (and the matching extra bucket-loop exit test). Our compiler knows the node is non-null inside the loop and drops it: 117 vs 126 bytes.
