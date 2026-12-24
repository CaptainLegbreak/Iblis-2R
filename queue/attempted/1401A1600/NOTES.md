
## 2r-8hy5 (claude), 2026-12-22 11:05:46Z

# 1401A1600 (2r-8hy5)
ControllerActionBegin, the twin of 1401A1730 (see its notes): post the input message with the 0x38-byte record at +8, free the
message data through g_141998D18 slot 4, set active (+0x4A) = 1, then when g_141E076A8 is null or its byte +0xB8 is 0 and
g_141DEBB28 != 0, find the first of the 138 bindings at g_1418F87D0 matching the input (sub_14012A190) and press it
(sub_14012A330(binding, input, true)); the original indexes the table (edi, `lea rbx,[r14+i*10]`).
best.cpp is the sibling's source adapted: same rbx/rdi swap as the sibling (action hash in rdi, zero in ebx in ours), plus the
original re-reads g_141E076A8 into rcx after each call and tests that rcx at the end; ours reads it fresh into rax there.
