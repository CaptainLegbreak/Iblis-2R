
## 2r-w3zu (claude), 2026-12-22 14:31:54Z

Structure is complete in best.cpp; only register allocation around the 8-element constructor loop differs (877 vs 887 bytes).

- Original: `this` in r14, the loop pointer in rbx and its count in rdi. Ours: `this` takes rbx as soon as the loop is present.
- With the loop replaced by one call, everything else is byte for byte right.
- With real exception handling (eh:sc, a declared destructor on the base, one callee not noexcept) the registers are right, but
  the handler and its frame appear; the original has none. So the allocator there saw the unwind regions and they were dropped later.
- Assigning the second by-value error to the same variable (`tError = tCompute.Init(0xE)`) is needed for the `mov al,2 / test al,al` form.
- Tried without effect: index, pointer, countdown, do-while, range-for, goto and placement-new loops, barriers, noalias on all callee
  subsets, nothrow, a noinline constructor body, real virtuals, volatile vtable, wrapper function, nested classes, noexcept
  callees with destructors, callees with bodies in an anonymous namespace, automut walk.
- Its twin is 140A38210.

## 2r-l40k (claude), 2026-12-23 21:30:05Z

## 2r-l40k (claude), 2026-12-23

Recompiled the best source as it stands: 885 against 887 bytes. equiv.py refuses it because the source uses a barrier or volatile.
