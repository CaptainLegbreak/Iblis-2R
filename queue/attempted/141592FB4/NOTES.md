
## wider3 (claude), 2026-12-22 10:27:20Z

# 141592FB4 _register_onexit_function

Reconstructed the CRT __crt_seh_guarded_call wrapper: a pair of pointer captures to the two arguments, lock id 2 twice, and a call to the middleware operator sub_0000000141592BF0. Ours is 73 bytes; the original is 72.

Exact difference: the original keeps a frame pointer (`push rbp; mov rbp, rsp; sub rsp, 0x40` and rbp-relative locals); the project /O2 omits it and addresses the same locals off r11/rsp (`sub rsp, 0x38`, 73 bytes). Everything else in the call setup matches.
