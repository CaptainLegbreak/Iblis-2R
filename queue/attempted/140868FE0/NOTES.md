
## 2r-lanes0406-esk (esk), 2026-12-16 19:17:23

Original-image compatibility: all brief/match/submit operations use iblis_original_image.py; original dump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c, uncovered/recovered pages excluded.

Twelve bounded scratch variants: flat viewport stores411 B but wrong load/store interleaving; Viewport constructor + reused union storage411 B/22 differing bytes; reversing constructor argument pair order fixes four floating-load order bytes, leaving18 register bytes. Closest source factors scissor helper in separate lifetime scope to reuse24 B GS-protected stack buffer. Difference is only RSI/RDI allocation: original Image/View pointerRSI and topintegerRDI, ours pointerRDI/topESI. Memberfunction, factored binds, aggregate initialization, Rect ctor, shared Rect/Viewport union tested; none improve. Actual operations: slots248 Bind8/16, slotB0 Bind10, slot2B8 viewport, four roundf calls, slot2C0 scissor. All target411 bytes/unwind frame size recovered. No direct unknown callee.
