
## 2r-hhbb (claude), 2026-12-12 22:31:13

Logic: if active, fire (store now at +0x50, set +0x58, tail-call 0x1401A1600) once 250000000 ticks have passed since +0x40, or 100000000 since +0x50 after the first fire.
The original computes now - [+0x50] before testing +0x58, then lays the not-started test out as `jge fire; ret`, and the started test as `jl ret` falling into the fire block.
Closest (56 vs 57, in best.cpp): hoist `nSinceLast = nNow - nLast`, then two separate `if (...) { fire } return;` blocks. The compiler still merges the two compares through a `jmp` to one shared `jl`.
Tried: ternary and bool local (setge), || and && forms, early returns, separate full fire blocks, goto into the fire block, reversed branch order. None kept the two compares apart.
