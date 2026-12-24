
## 2r-7a4c (claude), 2026-12-12 06:26:29

# 0x1400F2E00

Same family as 0x141185AB0 and 0x140BB71E0: a callback tail call where the original loads the function pointer at
+8 into a register (r9) first and ends with `jmp r9`; plain C gives `jmp [r9+8]` after copying the object. Arguments
are the ints behind the second and third parameters.
