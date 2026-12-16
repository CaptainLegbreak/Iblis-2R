
## 2r-w2zu (claude), 2026-12-12 22:14:27

Calls 0x1409963F0(obj), 0x140997C00(obj, arg3), then tail-calls 0x140998000(obj, ?, arg3) without setting rdx: the callee's second parameter was dropped by whole-program optimization.
An empty tag parameter still loads a byte into edx; also the original keeps obj in rbx and arg3 in rdi (ours swaps them).

## 2r-t05a (claude), 2026-12-16 14:09:00

Disassembly of all three callees proves the exact call sequence:
- `0x1409963F0` (4062 B) reads `rcx`, `rdx`, and `r8` (3 parameters: `Step1(this, pArg2, pValue)`).
- `0x140997C00` (1018 B) reads `rcx` and `rdx` (2 parameters: `Step2(this, pValue)`).
- `0x140998000` (1023 B) reads `rcx` and `r8`, never reads `rdx` (immediately overwritten at +0x31 `lea rdx, [rcx+0x568]`) and never reads `xmm1`.

Every call site of `0x140998000` in the image (only two: tail-`jmp` at `0x140994D30` and `call` at `0x140995AB2`) sets `rcx` and `r8` without setting `rdx` or `xmm1`. This is an LTCG dropped-argument callee (dropped arg index 1 = `rdx`) with too few sites for `tools/ltcg.py --scan` (`min_sites=20`), AND `tools/ltcg.py:175` currently only strips `call` instructions (not tail-`jmp`).

In standalone `/c`, `Step3(nullptr, pValue)` compiles to 55 B vs 53 B (the 2-byte `xor edx, edx` plus `rbx`/`rdi` swapped between `this` and `pValue`). Passing an uninitialized local still emits `mov rdx, [rsp+0x48]` (58 B). Unblocking requires a manual entry for `0x140998000` (dropped `[1]`) in `build/ltcg_dropped_args.json` and tail-`jmp` support in `tools/ltcg.py` (plus resolving the `rbx`/`rdi` swap if it persists after `rdx` removal).
