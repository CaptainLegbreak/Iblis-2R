
## 2r-l7c7 (claude-cloud7), 2026-12-22 05:06:24Z

# 0x140A58040 (VS) and look-alikes 0x140A58520 (stage 1, key | 1<<24) and 0x140A582B0 (stage 6, key | 6<<24)

D3D11 constant-buffer flush for one shader stage. this: byte 0 = use the 11.1 offset path; 14 bindings of 16 bytes
at +0x160 {UploadBuffer*, first, count in 16-byte constants}; dirty mask at +0x240. For each run of dirty bits:
zero the run's bindings (yes, before reading them, as the image does), then either upload each (null -> null,
no data -> pStatic, else CmdQueue::UploadConstants 0x140A57060 with key count | slot<<16 | stage<<24) and call the
stage's XSSetConstantBuffers through a vcall thunk (member pointer; VS = slot 7, thunk 0x140519EE8), or upload each
through 0x140A56E30 (bind flags 4) and call XSSetConstantBuffers1 (VS = slot 119, thunk 0x140A5C89C) with first and
count arrays. Queue: context at +0x20, 11.1 context at +0x28. Mask cleared at the end.

Best 601 vs 609 bytes. The original walks the bindings with a pointer biased to +0x168/+0x16C, tests the run
length before the loop setup and keeps nSlot/nLast in rsi/rdi; ours sets up first and swaps r12/r13 and the
callee-saved choice. Tried 32-bit/64-bit/int counters, pointer walks, branch order of the null/static/upload choice.
