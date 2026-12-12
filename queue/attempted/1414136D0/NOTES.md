
## 2r-whbo (claude), 2026-12-12 06:53:58

Same family as 0x1413BA630 (see its NOTES): zero stores, then the [rcx+8] buffer load, then *buf=0 and len=0 with immediates.
memset() for the zeroed block keeps the load after the stores, but the zero register is CSEd into the string part
(ours uses r8/rdx where the original uses immediates). Probably an LTCG-inlined string clear() from another file.
