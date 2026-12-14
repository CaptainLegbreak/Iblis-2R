
## 2r-8hy5 (claude), 2026-12-14 07:02:27

LTCG register knowledge: the original keeps the global pointer in rax and the argument in rdx across the call to sub_140189160, which a normal compile must treat as clobbered.
