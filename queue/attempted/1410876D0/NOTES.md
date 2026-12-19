
## 2r-pty9 (claude), 2026-12-12 23:10:25

Forwards eight arguments to its callee but writes the stack arguments at +0x20, +0x28, +0x30 and +0x40, leaving +0x38 unset, and does not tail-call. The callee most likely has nine parameters with the eighth dropped by LTCG; ltcg_dropped_args.json does not cover a dropped stack argument, so no plain source reproduces it. A same-arity forwarder compiles to a 5-byte jmp.

## 2r-7iaq (claude), 2026-12-19 03:41:14

Ported from the verified twin 0x0000000141087510 by tools/clone_port.py (same code once relocations are masked): DIFF
DIFF   sub_00000001410876D0: ours is 69 bytes, the original is 64
