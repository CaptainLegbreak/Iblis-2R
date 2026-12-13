
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 11:07:38

# 0x141087230 (lane 4)

Builds two {int* pResult, int nCount, int 0} ranges over one zeroed int (kept in rdx's home slot) and calls
0x141089940 with nine arguments, passing rcx/rdx/r8/r9 through and the 5th and 6th stack parameters on.

best.cpp is equal except one store: the original never writes the 8th argument ([rsp+0x38]) of 0x141089940.
Both call sites (0x141087294 in this function, 0x141087646 in 0x141087610) leave argument 7 (0-based) unset,
so LTCG dropped it. Needs an owner-approved ltcg_dropped_args.json entry: 0x141089940 dropped [7], 2 sites.
With it, best.cpp should match as is (the `0` for pDropped is what the entry strips).
