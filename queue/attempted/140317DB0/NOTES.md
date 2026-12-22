
## 2r-m2zg (claude), 2026-12-22 12:53:09Z

Equal except the unread argument 3 (r9) of 0x14035D020: our compiler emits `xor r9d, r9d` in both arms, before the jump to the shared call, where
tools/ltcg.py does not take it for a setup of that call. The source is the released candidate. The other `lea rdx` differences are the asserts' own, which are removed.
