
## 2r-w2zu (claude), 2026-12-12 22:23:57

Not a target: vcruntime lock teardown (counts down g_141D661C8, deleting each critical section in g_141D661A0 through an import); between identified runtime functions.

## 2r-t07m (claude), 2026-12-16 14:04:35

Microsoft runtime lock-table teardown (__vcrt_uninitialize_locks), compiled with /O1 (optimize for size: bottom-tested loop entered by jump, table address loaded inside the loop without hoisting). Under the fixed /O2 flags, MSVC rotates the loop and hoists the table base pointer into a callee-saved register (71 bytes vs 55 bytes).
