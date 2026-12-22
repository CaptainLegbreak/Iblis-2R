
## wider3 (claude), 2026-12-22 10:27:20Z

# 14158D7B0 setlocale

Reconstructed the CRT __crt_seh_guarded_call wrapper: call __acrt_eagerly_load_locale_apis() first, then a pair of pointer captures to the two arguments, lock id 4 twice, and a call to the middleware lambda operator sub_000000014158D4D4.

Exact difference: the original keeps a frame pointer (`push rbp; mov rbp, rsp; sub rsp, 0x40`, 76 bytes) and uses rbp-relative locals; the project /O2 omits the frame pointer, adds an extra `lea` for the captured argument and is 84 bytes.
