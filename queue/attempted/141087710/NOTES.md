
## 2r-pty9 (claude), 2026-12-12 23:10:17

Forwards eight arguments to its callee but writes the stack arguments at +0x20, +0x28, +0x30 and +0x40, leaving +0x38 unset, and does not tail-call. The callee most likely has nine parameters with the eighth dropped by LTCG; ltcg_dropped_args.json does not cover a dropped stack argument, so no plain source reproduces it. A same-arity forwarder compiles to a 5-byte jmp.
