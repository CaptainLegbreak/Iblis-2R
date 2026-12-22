
## 2r-m14k (claude), 2026-12-22 13:36:47Z

2r-m14k: the structure is right, registers differ: the three hash seeds are loaded once and the open one is loaded again later in the original (rdi doubles as the open flag), ours keeps it in r13. Also needs an entry in build/ltcg_dropped_args.json: 0x00000001401ED710 argument 1 (rdx), set by neither of its 2 direct call sites; the callee stores its own constant over it. Panel body: see 0x140CC6490 and 0x1401560B0 for the full version (all panels' side calls).
