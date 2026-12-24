# 0x14128F580 (g229, 799 bytes)

Same as 14128E230 but three extra stack arguments (args 5..7 at [rbp+0x80..0x90])
and handler constructor sub_00000001412F9E90 (same 0x3b8 block, 0x3a8 handler).
Source is the 14128E230 candidate with the callee address and argument count
changed (validated against this member's disassembly: all globals, callees and
offsets identical except the constructor target). Compiles 831 vs 799: same
32-byte hoist of the incoming stack arguments to local slots at entry and the
same r12/rdi role swap as 14128E230.
