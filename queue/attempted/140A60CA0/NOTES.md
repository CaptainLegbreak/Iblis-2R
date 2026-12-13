
## 2r-lym7 (claude), 2026-12-13 00:51:03

# 0x140A60CA0
sscanf_s instantiated in game code: va_start, then __stdio_common_vsscanf(*__local_stdio_scanf_options() | 1, buffer, -1, format, nullptr, args). Modelled with the CRT's inline layers (sscanf_s -> vsscanf_s -> _vsscanf_s_l); only the nonvolatile register choice differs (original keeps the format in rbx and the buffer in rdi, ours the reverse). Tried const/non-const params, flat and two-level inlines, local order.
