
## 2r-cx7a (claude), 2026-12-24 00:39:23Z

4 bytes: only xmm1 and xmm2 are swapped in the vectorised sum (the original adds the first 16 bytes to xmm1, ours to xmm2). Found: C++17, the sum over two pointers with the start value as an argument, the average in a local before the message's reference. Tried int and unsigned samples and sums, five spellings of the addition, std::accumulate, an empty loop, a 200 s walk (680 sources): the same 4 bytes

## 2r-l38k (claude), 2026-12-31 11:50:25Z

- 2r-l38k, Dec 31: 4 bytes, only the two partial sums (xmm1/xmm2) are swapped, as in 0x1412F2100. Also tried here without effect: std::accumulate and std::reduce copies, ivdep, copied iterators, wrapped iterators, do/while, 700 mixed forms, a 95 s walk. Near source: docs/handoff/lane38b/1412E7410.near.cpp
