
## 2r-8hy5 (claude), 2026-12-21 04:08:14Z

# 1401669C0 — notify every listener in a hash map (node+0x10, slot 1) unless muted (+0x28)

Best: candidate.cpp, 188 vs 187, using the tree's bucket iterator (operator++ from 1410EA6C0). Same blocks;
left: register roles (original event=rbx, bucket=rdi, node=rsi, end=rbp) and the first empty-bucket scan, which
in the original falls into a `test rsi` before leaving (ours leaves directly). Tried for/while forms, a merged
early-return test, an event local.
