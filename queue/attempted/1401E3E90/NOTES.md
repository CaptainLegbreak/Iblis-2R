
## 2r-8hy5 (claude), 2026-12-22 11:05:46Z

# 1401E3E90 (2r-8hy5)
ControllerActionBegin, the twin of 1401E3FC0 (see its notes): post the input message with the 0x38-byte record at +8, free the
message data through g_141A87F18 slot 4, set active (+0x4A) = 1, then when g_141EF6910 is null or its byte +0xB8 is 0 and
g_141EDADC8 != 0, find the first of the 138 bindings at g_1419E7830 matching the input (sub_140155210) and press it
(sub_1401553B0(binding, input, true)); the original indexes the table (edi, `lea rbx,[r14+i*10]`).
best.cpp is the sibling's source adapted: same rbx/rdi swap as the sibling (action hash in rdi, zero in ebx in ours), plus the
original re-reads g_141EF6910 into rcx after each call and tests that rcx at the end; ours reads it fresh into rax there.
