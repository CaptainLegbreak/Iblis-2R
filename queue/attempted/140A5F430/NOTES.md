
## 2r-l40k (claude), 2026-12-24 08:51:51Z

# 0x140A5F430: the GPU crash tracker's shader debug info callback (writes shader-%p-%p.nvdbg)

best.cpp has the frame, the calls and the order right; 11 diff lines are left, all in the file part:
- ours loads the handle (`mov rbx, [rsp+0x30]`) before testing the open's result and closes through rbx on both
  paths; the original loads it only in the success path and the failure path closes `[rsp+0x30]` itself, the two
  closes meeting at one CloseHandle call.

What it took: a lock guard holding the SRWLOCK pointer (the lock stays in rdi until the end), the data copy as the
0x1401048D0 array with an inline destructor, `unsigned long nWritten` at function scope (it has its own slot at
rsp+0x50), the handle in a small RAII struct, and `__declspec(noalias)` on 0x140BC66E0 (labelled non-original) so that
WriteFile doesn't force a reload.

Tried with no change: an early return on a failed open, the result in a named local, a local copy of the handle
without noalias (worse), a vanishing loop after the write, asmclimb (420 s).
