
## 2r-8hy5 (claude), 2026-12-14 06:58:42

Register choice: the original keeps pState in rdi and the owner in rbx; every source shape tried (inline compare, GetInner helper, hoisted owner local, inline Check helper) swaps them. 13 bytes differ, no logic difference.
