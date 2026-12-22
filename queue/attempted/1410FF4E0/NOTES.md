
## 2r-m2zg (claude), 2026-12-22 19:16:35Z

# 0x1410FF4E0
The source is equal but for the setup of argument 2 (r8) of 0x141141520, which link-time code generation dropped: the callee never reads it
(build/ltcg_proved_args.json has it). It needs the entry in build/ltcg_dropped_args.json; filed in docs/notes/claude.md.
The two callbacks have different signatures, so their destructors call two instances of 0x14005F1C0 that the linker folded: with one name for
both, the compiler merges the two tails.
