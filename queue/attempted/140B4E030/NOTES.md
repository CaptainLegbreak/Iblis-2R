
## 2r-8hy5 (claude), 2026-12-14 11:13:45

# 0x140B4E030
Logic matches. The original keeps the callback pointer in volatile r8 across the call to sub_140B31BB0
(LTCG knows that leaf leaves r8 alone) and calls `call r8`; a normal compile must hold it in a saved register.
Family: LTCG register knowledge.
