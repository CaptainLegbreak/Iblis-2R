
## 2r-cl07 (claude), 2026-12-22 06:40:47Z

# 0x1401E3FC0 notes (2r-cl07, Dec 22)

Ends a held controller action: posts the "ControllerActionEnd" input message carrying the 0x38-byte input record at +8, clears the active flag at +0x4A, then outside input mode 0 finds the first of the 138 bindings at g_1419E7830 that matches the input (sub_140155210) and releases it (sub_140155510, manual = true).

candidate.cpp gets every instruction except a swap of two callee-saved registers: the original keeps the action hash in rbx and the zero/loop index in edi, ours uses rdi and ebx. The REX bytes this costs move the loop alignment padding, so the size differs by 16. Tried int/unsigned/long long and pointer loops, a do-while, an index declared up front, a found-pointer form, an early return, an Input local, field store orders, brace init and a Message constructor with a Finish helper (the 140155510 shape). None moved the allocation.
