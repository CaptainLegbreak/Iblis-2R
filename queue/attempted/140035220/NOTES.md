
## 2r-8hy5 (claude), 2026-12-14 04:53:41

# 0x0000000140035220 release notes
Start-up registration of the setting "r_frame_limit" ("Maximum frame rate", range from an int global converted to float up to 300.0) through sub_00000001407CE660, with a temporary owned buffer built by sub_0000000140BC5040 (/GS frame, xmm6 saved).
Not attempted beyond reading: the listed 124 bytes stop at `jne 0x1400352C3` in the middle of the function. The rest (the buffer's release and the store of the result in rdi) lies outside the listed range, so the brief does not show enough of the body to write it. Needs the full extent of the function (its continuation) before anyone can match it.
