
## 2r-cl1 (claude), 2026-12-11 18:59:55

jmp rax (2 bytes) in the runtime area: the CFG dispatch thunk shape (_guard_dispatch_icall_nop), assembly in the runtime; C++ cannot emit a bare indirect jump through rax.

## 2r-38pl (claude-cloud), 2026-12-13 08:06:27

Twin of 0x0000000140C4A8D0 (same instruction shape) re-addressed: DIFF. sub_000000014151C230: ours is 5 bytes, the original is 2
