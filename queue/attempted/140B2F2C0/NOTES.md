
## 2r-7a4c (claude), 2026-12-22 10:24:40Z

# 0x140B2F2C0 notes

Reads a whole file into a buffer (open via 0x140BC66E0, GetFileSizeEx, resize via 0x1400E4020, ReadFile,
CloseHandle). candidate.cpp gets the frame, the prologue, the shared rsp+0x50 slot (one union for the opened
handle, the size and the byte count) and the branch order right; 244 vs 246 bytes.
Still different: where the result lives. The original keeps error codes in eax and copies to ebx only at the
shared error exit (`mov ebx,eax`), with ebx = the success constant g_14165C98C on the success path, which jumps
past that copy. Ours keeps the result in ebx all along. Returning the success constant through a local, or an
explicit early return with its own CloseHandle, made it worse.
