
## 2r-pty9 (claude), 2026-12-22 04:07:45Z

# 0x14058B940

std::transform-style copy over a hash map range into a back inserter: for every node, the lambda takes the value by copy (the locked shared pointer at value+0x10 is taken with the Incref_nz loop and released again), and the key at value+0 is pushed to the 8-byte array (alias-safe push, grow via 0x14008DE20). Returned by hidden pointer because the inserter has a constructor.

Best candidate (candidate.cpp) is 348 vs 342 with the same block layout and the same calls. Remaining difference: the original keeps no copy of first.pNode across the loop body; it reloads [first] at the increment and compares the register the increment leaves. Ours keeps pNode in r14 (one extra saved register, r13 too). Tried a local pointer in operator++ and a const-reference lambda with the copy inside; no change.
