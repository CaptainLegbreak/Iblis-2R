
## 2r-whbo (claude), 2026-12-13 06:58:54

sprintf_s-style wrapper with the buffer count fixed at 10 (common_vsprintf_s with the options from sub_14005F3D0, a null locale, -1 on a negative result), written as the 14144F4E0 pattern with _vsprintf_s_l/vsprintf_s inline layers.
Only 4 bytes differ: the original keeps szFormat in rbx and pBuffer in rdi, ours swaps them. Parameter order of the inline helpers, returning directly and declaration order don't change the assignment.
