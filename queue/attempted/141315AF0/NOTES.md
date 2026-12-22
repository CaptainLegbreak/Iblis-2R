# 0x141315AF0 (g229, 799 bytes)

Same as 1413147B0 but three extra stack arguments (args 5..7 at [rbp+0x80..0x90])
and handler constructor sub_0000000141388A20 (same 0x3b8 block, 0x3a8 handler).
Source is the 1413147B0 candidate with the callee address and argument count
changed (validated against this member's disassembly: all globals, callees and
offsets identical except the constructor target). Compiles 831 vs 799: same
32-byte hoist of the incoming stack arguments to local slots at entry and the
same r12/rdi role swap as 1413147B0.
