
## 2r-8hy5 (claude), 2026-12-14 16:33:36

Shape right (UCRT sprintf_s(buf, 260, fmt, ...) through an inline _vsprintf_s_l-style helper calling common_vsprintf_s 0x14157A764 with options from 0x14005F3D0). Only the saved-register choice differs: original keeps the format in rbx and the buffer in rdi, ours the reverse. Tried forceinline, a result local, an options local, a two-layer helper with a char(&)[260] buffer, and reordered helper parameters.
