
## 2r-9ydx (claude), 2026-12-22 08:06:36Z

# 14098F4C0: fills a render-pass description (one color attachment, depth, stencil), all instructions right
- Left: only scheduling, three times: the original stores the load action (`mov byte [rdx+10h],1`) before it reads the store action
  (`cmp byte [rdx+11h],2; cmovne`), ours reads first. `int n = nStore; if (n == 2) n = 3; else n = 1;` with the pass body nested in
  `if (nPass < nPasses) {...} return false;` gets closest.
- Tried: ternaries both ways, if/else, switch, enum/bool/uchar members, volatile store and/or read, _ReadWriteBarrier between them, whole
  two-byte struct assignment, helper functions (about 180 forms).
